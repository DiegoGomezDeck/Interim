package com.consultar.interim.disk;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class DiskController {

   private static final long        STSKENA_NANOSECONDS = 2 * AltoTiming.NOMINAL_CYCLE_NANOSECONDS;
   private static final long        WAKEKWD_NANOSECONDS = AltoTiming.NOMINAL_CYCLE_NANOSECONDS;
   private static final long        WDALLOW_NANOSECONDS = 2 * AltoTiming.NOMINAL_CYCLE_NANOSECONDS;
   private static final long        SECLATE_NANOSECONDS = 86000;
   private static final long        READY_NANOSECONDS   = 2070000;
   private static final long        ADDRACK_NANOSECONDS = 35000;
   private static final long        TIMEOUT_NANOSECONDS = 69000;
   private static final int         SECTOR_SHIFT        = 12;
   private static final short       SECTOR_BITS         = (short) 0170000;
   private static final short       S_4_TO_7            = (short) 07400;
   private static final short       SEEKFAIL            = (short) 0200;
   private static final short       SEEK                = (short) 0100;
   private static final short       NOTRDY              = (short) 040;
   private static final short       DATALATE            = (short) 020;
   private static final short       CHSM                = (short) 04;
   private static final short       S_12_14_15          = (short) 013;
   private static final short       FATAL_ERRORS        = (short) (DiskController.SEEKFAIL & 0xFFFF | DiskController.NOTRDY & 0xFFFF
         | DiskController.DATALATE & 0xFFFF);
   private static final short       ERROR_LATCHES       = (short) (DiskController.SEEKFAIL & 0xFFFF | DiskController.NOTRDY & 0xFFFF
         | DiskController.DATALATE & 0xFFFF | DiskController.CHSM & 0xFFFF);
   private static final Word16Field A_14                = new Word16Field(1, 1);
   private static final Word16Field A_15                = new Word16Field(0, 1);
   private static final Word16Field XFEROFF             = new Word16Field(14, 1);
   private static final Word16Field WDINHIB             = new Word16Field(13, 1);
   private static final Word16Field WFFO                = new Word16Field(11, 1);
   private static final Word16Field SENDADR             = new Word16Field(10, 1);

   private final Scheduler       _scheduler;
   private final PriorityEncoder _wakeups;
   private DiskSectorPulse       _sectorPulse;
   private DiskWordTime          _wordTime;
   private DiskCarry             _carry;
   private DiskSeclate           _seclateTime;
   private DiskReadyOneShot      _readyOneShotEnd;
   private DiskSeekEnd           _drive0SeekEnd;
   private DiskSeekEnd           _drive1SeekEnd;
   private DiskStrobon           _strobonTime;
   private DiskSTSKENA           _stskenaTime;
   private DiskWAKEKWDT          _wakekwdtTime;
   private DiabloDrive           _drive0;
   private DiabloDrive           _drive1;
   private DiabloDrive           _selectedDrive;
   private int                   _sector;
   private int                   _sectorWordTime;
   private int                   _wordTimesLeft;
   private short                 _kstat;
   private boolean               _seclate;
   private boolean               _readyOneShot;
   private boolean               _xferoff;
   private boolean               _wdinhib;
   private boolean               _wffo;
   private boolean               _sendadr;
   private boolean               _bitCounterEnabled;
   private boolean               _wdinit;
   private boolean               _wddone;
   private boolean               _kdataLoaded;
   private boolean               _syncWordWritten;
   private short                 _inputData;
   private short                 _kdata;
   private KADR                  _kadr;
   private boolean               _strobon;
   private boolean               _restore;
   private NoSeekObserver        _noSeekObserver;
   private SeekObserver          _seekObserver;

   private void setKSTAT(short bits) {
      _kstat = Word16.fromInt(_kstat & 0xFFFF | bits & 0xFFFF);
   }

   private void clearKSTAT(short bits) {
      _kstat = Word16.fromInt(_kstat & 0xFFFF & ~(bits & 0xFFFF));
   }

   private void sampleREADY() {
      if (!_selectedDrive.isLoaded()) {
         latchNOTRDY();
      }
   }

   private void latchNOTRDY() {
      setKSTAT(DiskController.NOTRDY);
      errwake();
   }

   private void triggerReadyOneShot() {
      _readyOneShot = !_selectedDrive.isLoaded();
      if (_readyOneShot) {
         _scheduler.reschedule(_readyOneShotEnd, AltoTiming.schedulerNanoseconds(DiskController.READY_NANOSECONDS));
      }
   }

   private void errwake() {
      if (!_readyOneShot && (_kstat & 0xFFFF & (DiskController.NOTRDY & 0xFFFF)) != 0) {
         setSTSKENA();
      }
   }

   private void setSTSKENA() {
      _wakeups.assertWakeup(Task.KSEC);
   }

   private void nextSector() {
      _sector          = (_sector + 1) % DiskAddress.TRACK_SECTORS;
      _kstat           = Word16.fromInt((_kstat & 0xFFFF & ~(DiskController.SECTOR_BITS & 0xFFFF)) | (_sector << DiskController.SECTOR_SHIFT));
      _syncWordWritten = false;
      _selectedDrive.selectSector(_sector);
   }

   private void startWordTimes(long sinceSectorPulse, long skew) {
      _sectorWordTime = Conversions.lowIntOf(sinceSectorPulse / wordNanoseconds());
      _wordTimesLeft  = Conversions.lowIntOf((_selectedDrive.model().sectorNanoseconds() - sinceSectorPulse) / wordNanoseconds());
      _scheduler.reschedule(_wordTime, AltoTiming.schedulerNanoseconds(wordNanoseconds()) - skew);
   }

   private void spinDisk() {
      final boolean wordDone = isBitCounting();
      if (rwGates()) {
         transferWord();
      }
      if (wordDone && _wdinhib) {
         _wddone = true;
      }
      else if (wordDone) {
         _scheduler.reschedule(_wakekwdtTime, DiskController.WAKEKWD_NANOSECONDS);
      }
   }

   private boolean rwGates() {
      return !stskena() && (_kstat & 0xFFFF & (DiskController.FATAL_ERRORS & 0xFFFF)) == 0;
   }

   private void transferWord() {
      final short word = _selectedDrive.read(_sectorWordTime);
      if (!_seclate && isBitCounting()) {
         if (!_xferoff && _kadr.isWrite()) {
            writeWord();
         }
         else if (!_xferoff) {
            _inputData = word;
         }
      }
      if (!_kadr.isWrite() && !_wffo && (word & 0xFFFF) == (DiabloDrive.SYNC_WORD & 0xFFFF)) {
         _bitCounterEnabled = true;
      }
      else if (_kadr.isWrite() && _wffo && (_kdata & 0xFFFF) == (DiabloDrive.SYNC_WORD & 0xFFFF) && !_syncWordWritten) {
         startRecordWrite();
      }
   }

   private void writeWord() {
      if (_kdataLoaded) {
         _inputData   = _kdata;
         _kdataLoaded = false;
      }
      if (_syncWordWritten) {
         _selectedDrive.write(outgoingWordTime(), _kdata);
      }
   }

   private void startRecordWrite() {
      _syncWordWritten = true;
      if (_kadr.hasRecord()) {
         _selectedDrive.startRecord(_kadr.record(), outgoingWordTime());
      }
   }

   private int outgoingWordTime() {
      return _sectorWordTime + 1;
   }

   private boolean stskena() {
      return _wakeups.hasWakeup(Task.KSEC);
   }

   private boolean wdtskena() {
      return !_wdinhib && _wakeups.hasWakeup(Task.KWD);
   }

   private boolean isBitCounting() {
      return _wffo || _bitCounterEnabled;
   }

   private void seek(int cylinder) {
      if (!_selectedDrive.isLoaded()) {
         setKSTAT(DiskController.SEEKFAIL);
         holdStrobon(DiskController.TIMEOUT_NANOSECONDS);
         return;
      }
      holdStrobon(DiskController.ADDRACK_NANOSECONDS);
      if (cylinder >= _selectedDrive.model().cylinders()) {
         setKSTAT(DiskController.SEEKFAIL);
         return;
      }
      if (cylinder == _selectedDrive.cylinder()) {
         return;
      }
      _scheduler.schedule(seekEndOf(_selectedDrive),
                          AltoTiming.schedulerNanoseconds(_selectedDrive.model().seekNanoseconds(Math.abs(cylinder - _selectedDrive.cylinder()))));
      _seekObserver.seekStarted(_scheduler.cycles(), selectedUnit(), _selectedDrive.model(), _selectedDrive.cylinder(), cylinder);
      _selectedDrive.startSeek(cylinder);
   }

   private void holdStrobon(long nanoseconds) {
      _strobon = true;
      _scheduler.reschedule(_strobonTime, AltoTiming.schedulerNanoseconds(nanoseconds));
   }

   private DiabloDrive drive(DiskUnit unit) {
      return unit == DiskUnit.DP0 ? _drive0 : _drive1;
   }

   private DiskSeekEnd seekEndOf(DiabloDrive seekingDrive) {
      return seekingDrive == _drive0 ? _drive0SeekEnd : _drive1SeekEnd;
   }

   private DiskUnit selectedUnit() {
      return _selectedDrive == _drive0 ? DiskUnit.DP0 : DiskUnit.DP1;
   }

   private boolean isReady() {
      return _selectedDrive.isLoaded() && !_selectedDrive.isSeeking();
   }

   private long wordNanoseconds() {
      return _selectedDrive.model().wordNanoseconds();
   }

   private long carryNanoseconds() {
      return wordNanoseconds() - wordNanoseconds() / Word16.BITS;
   }

   public DiskController(Scheduler scheduler, PriorityEncoder wakeups) {
      _scheduler         = scheduler;
      _wakeups           = wakeups;
      _sectorPulse       = new DiskSectorPulse();
      _wordTime          = new DiskWordTime();
      _carry             = new DiskCarry();
      _seclateTime       = new DiskSeclate();
      _readyOneShotEnd   = new DiskReadyOneShot();
      _drive0SeekEnd     = new DiskSeekEnd();
      _drive1SeekEnd     = new DiskSeekEnd();
      _strobonTime       = new DiskStrobon();
      _stskenaTime       = new DiskSTSKENA();
      _wakekwdtTime      = new DiskWAKEKWDT();
      _drive0            = new DiabloDrive();
      _drive1            = new DiabloDrive();
      _selectedDrive     = _drive0;
      _sector            = 0;
      _sectorWordTime    = 0;
      _wordTimesLeft     = 0;
      _kstat             = (short) 0;
      _seclate           = false;
      _readyOneShot      = false;
      _xferoff           = true;
      _wdinhib           = true;
      _wffo              = false;
      _sendadr           = false;
      _bitCounterEnabled = false;
      _wdinit            = false;
      _wddone            = false;
      _kdataLoaded       = false;
      _syncWordWritten   = false;
      _inputData         = (short) 0;
      _kdata             = (short) 0;
      _kadr              = new KADR();
      _strobon           = false;
      _restore           = false;
      _noSeekObserver    = new NoSeekObserver();
      _seekObserver      = _noSeekObserver;
   }

   public final void connect(SeekObserver seekObserver) {
      _seekObserver = seekObserver;
   }

   public final void loadPack(DiskUnit unit, DiskPack pack) {
      final DiabloDrive changed = drive(unit);
      if (changed == _selectedDrive && changed.isLoaded()) {
         latchNOTRDY();
      }
      changed.loadPack(pack);
   }

   public final void registerEvents() {
      _scheduler.add("disk sector pulse", _sectorPulse);
      _scheduler.add("disk word time", _wordTime);
      _scheduler.add("disk carry", _carry);
      _scheduler.add("disk SECLATE", _seclateTime);
      _scheduler.add("disk ready one-shot", _readyOneShotEnd);
      _scheduler.add("disk drive 0 seek end", _drive0SeekEnd);
      _scheduler.add("disk drive 1 seek end", _drive1SeekEnd);
      _scheduler.add("disk STROBON", _strobonTime);
      _scheduler.add("disk STSKENA", _stskenaTime);
      _scheduler.add("disk WAKEKWDT'", _wakekwdtTime);
   }

   public final void reset() {
      _sectorPulse.connect(this);
      _wordTime.connect(this);
      _carry.connect(this);
      _seclateTime.connect(this);
      _readyOneShotEnd.connect(this);
      _drive0SeekEnd.connect(this, DiskUnit.DP0);
      _drive1SeekEnd.connect(this, DiskUnit.DP1);
      _strobonTime.connect(this);
      _stskenaTime.connect(this);
      _wakekwdtTime.connect(this);
      setSTSKENA();
      sampleREADY();
      _scheduler.schedule(_sectorPulse, 0);
   }

   public final short kstat() {
      return Word16.fromInt(_kstat & 0xFFFF | DiskController.S_4_TO_7 & 0xFFFF | (_selectedDrive.isSeeking() ? DiskController.SEEK & 0xFFFF : 0));
   }

   public final short kdata() {
      return _inputData;
   }

   public final void loadKDATA(short bus) {
      _kdata       = bus;
      _kdataLoaded = true;
   }

   public final void loadKADR(short bus) {
      _kadr.load(bus);
      _syncWordWritten = false;
      _selectedDrive   = drive(DiskController.A_14.isSetIn(_kdata) ? DiskUnit.DP1 : DiskUnit.DP0);
      _selectedDrive.selectHead(DiskAddress.headOf(_kdata));
      _restore = DiskController.A_15.isSetIn(_kdata);
      sampleREADY();
   }

   public final void loadKCOMM(short bus) {
      final boolean wasInhibited = _wdinhib;
      _xferoff           = DiskController.XFEROFF.isSetIn(bus);
      _wdinhib           = DiskController.WDINHIB.isSetIn(bus);
      _wffo              = DiskController.WFFO.isSetIn(bus);
      _sendadr           = DiskController.SENDADR.isSetIn(bus);
      _bitCounterEnabled = _wffo;
      if (_wdinhib) {
         _wdinit = true;
         _wakeups.removeWakeup(Task.KWD);
      }
      else if (wasInhibited && _wddone) {
         _scheduler.reschedule(_wakekwdtTime, DiskController.WDALLOW_NANOSECONDS);
      }
   }

   public final void clrstat() {
      clearKSTAT(DiskController.ERROR_LATCHES);
      _seclate = false;
      triggerReadyOneShot();
      sampleREADY();
   }

   public final void loadKSTAT(short bus) {
      final int busBits = (bus & 0xFFFF & (DiskController.S_12_14_15 & 0xFFFF)) | (~(bus & 0xFFFF) & (DiskController.CHSM & 0xFFFF));
      _kstat = Word16.fromInt((_kstat & 0xFFFF & ~(DiskController.S_12_14_15 & 0xFFFF)) | busBits);
   }

   public final boolean wdinit() {
      return _wdinit;
   }

   public final void blockKSEC() {
      _wakeups.removeWakeup(Task.KSEC);
      errwake();
   }

   public final void stopKSYSCLK() {
      _scheduler.postpone(_stskenaTime, AltoTiming.NOMINAL_CYCLE_NANOSECONDS);
      _scheduler.postpone(_wakekwdtTime, AltoTiming.NOMINAL_CYCLE_NANOSECONDS);
   }

   public final void blockKWD() {
      _wakeups.removeWakeup(Task.KWD);
      if (!_wdinhib) {
         _wdinit = false;
      }
   }

   public final boolean xfrdat() {
      return _kadr.xfrdat();
   }

   public final int rwc() {
      return _kadr.rwc();
   }

   public final int recno() {
      return _kadr.recno();
   }

   public final void increcno() {
      _kadr.increcno();
      _syncWordWritten = false;
   }

   public final boolean swrnrdy() {
      return !isReady();
   }

   public final boolean nfer() {
      return (_kstat & 0xFFFF & (DiskController.FATAL_ERRORS & 0xFFFF)) == 0 && _selectedDrive.isLoaded();
   }

   public final void strobe() {
      seek(_sendadr && !_restore ? DiskAddress.cylinderOf(_kdata) : 0);
   }

   public final boolean strobon() {
      return _strobon;
   }

   public final void endStrobe() {
      _strobon = false;
   }

   public final void sectorPulse(long skew) {
      nextSector();
      _scheduler.schedule(_sectorPulse, AltoTiming.schedulerNanoseconds(_selectedDrive.model().sectorNanoseconds()) - skew);
      if (_selectedDrive.isLoaded()) {
         _scheduler.reschedule(_stskenaTime, DiskController.STSKENA_NANOSECONDS);
         _seclate = false;
         _scheduler.schedule(_seclateTime, AltoTiming.schedulerNanoseconds(DiskController.SECLATE_NANOSECONDS) - skew);
         return;
      }
      startWordTimes(0, skew);
   }

   public final void wordTime(long skew) {
      spinDisk();
      _sectorWordTime++;
      _wordTimesLeft--;
      if (_wordTimesLeft > 0) {
         _scheduler.schedule(_wordTime, AltoTiming.schedulerNanoseconds(wordNanoseconds()) - skew);
         _scheduler.schedule(_carry, AltoTiming.schedulerNanoseconds(carryNanoseconds()) - skew);
      }
   }

   public final void carry() {
      if (wdtskena()) {
         setKSTAT(DiskController.DATALATE);
      }
   }

   public final void seclate(long skew) {
      startWordTimes(DiskController.SECLATE_NANOSECONDS, skew);
      if (stskena()) {
         _seclate = true;
         setKSTAT(DiskController.DATALATE);
      }
   }

   public final void endReadyOneShot() {
      _readyOneShot = false;
      errwake();
   }

   public final void endSeek(DiskUnit unit) {
      drive(unit).endSeek();
      _restore = false;
   }

   public final void clockSTSKENA() {
      setSTSKENA();
   }

   public final void clockWAKEKWDT() {
      _wddone = _wdinhib;
      if (!_wdinhib) {
         _wakeups.assertWakeup(Task.KWD);
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("drive 0");
      _drive0.saveTo(writer);
      writer.closeSection();
      writer.openSection("drive 1");
      _drive1.saveTo(writer);
      writer.closeSection();
      writer.writeBool("selectsDrive1", _selectedDrive == _drive1);
      writer.writeInt("sector", _sector);
      writer.writeInt("sectorWordTime", _sectorWordTime);
      writer.writeInt("wordTimesLeft", _wordTimesLeft);
      writer.writeWord("KSTAT", _kstat);
      writer.writeBool("SECLATE", _seclate);
      writer.writeBool("readyOneShot", _readyOneShot);
      writer.writeBool("XFEROFF", _xferoff);
      writer.writeBool("WDINHIB", _wdinhib);
      writer.writeBool("WFFO", _wffo);
      writer.writeBool("SENDADR", _sendadr);
      writer.writeBool("bitCounterEnabled", _bitCounterEnabled);
      writer.writeBool("WDINIT", _wdinit);
      writer.writeBool("WDDONE", _wddone);
      writer.writeBool("kdataLoaded", _kdataLoaded);
      writer.writeBool("syncWordWritten", _syncWordWritten);
      writer.writeWord("inputData", _inputData);
      writer.writeWord("KDATA", _kdata);
      _kadr.saveTo(writer);
      writer.writeBool("STROBON", _strobon);
      writer.writeBool("restore", _restore);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("drive 0");
      _drive0.restoreFrom(reader);
      reader.closeSection();
      reader.openSection("drive 1");
      _drive1.restoreFrom(reader);
      reader.closeSection();
      _selectedDrive     = reader.readBool("selectsDrive1", _selectedDrive == _drive1) ? _drive1 : _drive0;
      _sector            = reader.readInt("sector", _sector);
      _sectorWordTime    = reader.readInt("sectorWordTime", _sectorWordTime);
      _wordTimesLeft     = reader.readInt("wordTimesLeft", _wordTimesLeft);
      _kstat             = reader.readWord("KSTAT", _kstat);
      _seclate           = reader.readBool("SECLATE", _seclate);
      _readyOneShot      = reader.readBool("readyOneShot", _readyOneShot);
      _xferoff           = reader.readBool("XFEROFF", _xferoff);
      _wdinhib           = reader.readBool("WDINHIB", _wdinhib);
      _wffo              = reader.readBool("WFFO", _wffo);
      _sendadr           = reader.readBool("SENDADR", _sendadr);
      _bitCounterEnabled = reader.readBool("bitCounterEnabled", _bitCounterEnabled);
      _wdinit            = reader.readBool("WDINIT", _wdinit);
      _wddone            = reader.readBool("WDDONE", _wddone);
      _kdataLoaded       = reader.readBool("kdataLoaded", _kdataLoaded);
      _syncWordWritten   = reader.readBool("syncWordWritten", _syncWordWritten);
      _inputData         = reader.readWord("inputData", _inputData);
      _kdata             = reader.readWord("KDATA", _kdata);
      _kadr.restoreFrom(reader);
      _strobon = reader.readBool("STROBON", _strobon);
      _restore = reader.readBool("restore", _restore);
   }

   public void dispose() {
   }

}

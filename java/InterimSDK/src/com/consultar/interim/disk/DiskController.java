package com.consultar.interim.disk;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.timing.ScheduledEvents;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class DiskController {

   private static final int         WORD_BITS           = 16;
   private static final long        STSKENA_NANOSECONDS = 2 * AltoTiming.CYCLE_NANOSECONDS;
   private static final long        WAKEKWD_NANOSECONDS = AltoTiming.CYCLE_NANOSECONDS;
   private static final long        WDALLOW_NANOSECONDS = 2 * AltoTiming.CYCLE_NANOSECONDS;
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
   private static final short       SYNC_WORD           = (short) 1;
   private static final short       BUS_8_TO_13         = (short) 0374;
   private static final short       A36_A37             = (short) 0377;
   private static final short       RECNO_0             = (short) 01;
   private static final short       RECNO_1             = (short) 02;
   private static final int         READ_ACTION         = 0;
   private static final int         CHECK_ACTION        = 1;
   private static final int         RWC_READ            = 0;
   private static final int         RWC_CHECK           = 2;
   private static final int         RWC_WRITE           = 3;
   private static final int         RECORD_SHIFT        = 2;
   private static final int         RECORDS             = 3;
   private static final int         NEXT_08             = 2;
   private static final int         NEXT_09             = 1;
   private static final Word16Field A_14                = new Word16Field(1, 1);
   private static final Word16Field A_15                = new Word16Field(0, 1);
   private static final Word16Field C_8_TO_9            = new Word16Field(6, 2);
   private static final Word16Field C_14                = new Word16Field(1, 1);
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
   private short                 _kadr;
   private int                   _record;
   private boolean               _dataTransfer;
   private boolean               _strobon;
   private boolean               _restore;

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
         _scheduler.reschedule(_readyOneShotEnd, AltoTiming.clockTime(DiskController.READY_NANOSECONDS));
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
      _scheduler.reschedule(_wordTime, AltoTiming.clockTime(wordNanoseconds()) - skew);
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
         if (!_xferoff && isWrite()) {
            writeWord();
         }
         else if (!_xferoff) {
            _inputData = word;
         }
      }
      if (!isWrite() && !_wffo && (word & 0xFFFF) == (DiskController.SYNC_WORD & 0xFFFF)) {
         _bitCounterEnabled = true;
      }
      else if (isWrite() && _wffo && (_kdata & 0xFFFF) == (DiskController.SYNC_WORD & 0xFFFF) && !_syncWordWritten) {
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
      if (_record < DiskController.RECORDS) {
         _selectedDrive.startRecord(DiskRecord.forValue(_record), outgoingWordTime());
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

   private boolean isWrite() {
      return rwc() == DiskController.RWC_WRITE;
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
                          AltoTiming.clockTime(DiabloDrive.seekNanoseconds(Math.abs(cylinder - _selectedDrive.cylinder()))));
      _selectedDrive.startSeek(cylinder);
   }

   private void holdStrobon(long nanoseconds) {
      _strobon = true;
      _scheduler.reschedule(_strobonTime, AltoTiming.clockTime(nanoseconds));
   }

   private DiabloDrive drive(DiskUnit unit) {
      return unit == DiskUnit.DP0 ? _drive0 : _drive1;
   }

   private DiskSeekEnd seekEndOf(DiabloDrive seekingDrive) {
      return seekingDrive == _drive0 ? _drive0SeekEnd : _drive1SeekEnd;
   }

   private boolean isReady() {
      return _selectedDrive.isLoaded() && !_selectedDrive.isSeeking();
   }

   private long wordNanoseconds() {
      return _selectedDrive.model().wordNanoseconds();
   }

   private long carryNanoseconds() {
      return wordNanoseconds() - wordNanoseconds() / DiskController.WORD_BITS;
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
      _kadr              = (short) 0;
      _record            = 0;
      _dataTransfer      = false;
      _strobon           = false;
      _restore           = false;
   }

   public final void loadPack(DiskUnit unit, DiskPack pack) {
      final DiabloDrive changed = drive(unit);
      if (changed == _selectedDrive && changed.isLoaded()) {
         latchNOTRDY();
      }
      changed.loadPack(pack);
   }

   public final void addEventsTo(ScheduledEvents events) {
      events.add(_sectorPulse);
      events.add(_wordTime);
      events.add(_carry);
      events.add(_seclateTime);
      events.add(_readyOneShotEnd);
      events.add(_drive0SeekEnd);
      events.add(_drive1SeekEnd);
      events.add(_strobonTime);
      events.add(_stskenaTime);
      events.add(_wakekwdtTime);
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
      _kadr            = Word16.fromInt(bus & 0xFFFF & (DiskController.BUS_8_TO_13 & 0xFFFF));
      _record          = 0;
      _syncWordWritten = false;
      _dataTransfer    = !DiskController.C_14.isSetIn(bus);
      _selectedDrive   = drive(DiskController.A_14.isSetIn(_kdata) ? DiskUnit.DP1 : DiskUnit.DP0);
      _selectedDrive.selectHead(DiskAddress.fromRDA(_kdata).head());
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
      _scheduler.postpone(_stskenaTime, AltoTiming.CYCLE_NANOSECONDS);
      _scheduler.postpone(_wakekwdtTime, AltoTiming.CYCLE_NANOSECONDS);
   }

   public final void blockKWD() {
      _wakeups.removeWakeup(Task.KWD);
      if (!_wdinhib) {
         _wdinit = false;
      }
   }

   public final boolean xfrdat() {
      return _dataTransfer;
   }

   public final int rwc() {
      final int action = DiskController.C_8_TO_9.extractFrom(_kadr);
      if (action == DiskController.READ_ACTION) {
         return DiskController.RWC_READ;
      }
      return action == DiskController.CHECK_ACTION ? DiskController.RWC_CHECK : DiskController.RWC_WRITE;
   }

   public final int recno() {
      return ((_kadr & 0xFFFF & (DiskController.RECNO_0 & 0xFFFF)) != 0 ? DiskController.NEXT_08 : 0)
            | ((_kadr & 0xFFFF & (DiskController.RECNO_1 & 0xFFFF)) != 0 ? DiskController.NEXT_09 : 0);
   }

   public final void increcno() {
      final short recno1 = (short) ((_kadr & 0xFFFF & (DiskController.RECNO_0 & 0xFFFF)) != 0 ? DiskController.RECNO_1 & 0xFFFF : 0);
      final short recno0 = (short) ((_kadr & 0xFFFF & (DiskController.RECNO_1 & 0xFFFF)) != 0 ? 0 : DiskController.RECNO_0 & 0xFFFF);
      _kadr = Word16.fromInt((Word16.shiftLeft(_kadr, DiskController.RECORD_SHIFT) & 0xFFFF & (DiskController.A36_A37 & 0xFFFF)) | recno1 & 0xFFFF
            | recno0 & 0xFFFF);
      _record++;
      _syncWordWritten = false;
   }

   public final boolean swrnrdy() {
      return !isReady();
   }

   public final boolean nfer() {
      return (_kstat & 0xFFFF & (DiskController.FATAL_ERRORS & 0xFFFF)) == 0 && _selectedDrive.isLoaded();
   }

   public final void strobe() {
      seek(_sendadr && !_restore ? DiskAddress.fromRDA(_kdata).cylinder() : 0);
   }

   public final boolean strobon() {
      return _strobon;
   }

   public final void endStrobe() {
      _strobon = false;
   }

   public final void sectorPulse(long skew) {
      nextSector();
      _scheduler.schedule(_sectorPulse, AltoTiming.clockTime(_selectedDrive.model().sectorNanoseconds()) - skew);
      if (_selectedDrive.isLoaded()) {
         _scheduler.reschedule(_stskenaTime, DiskController.STSKENA_NANOSECONDS);
         _seclate = false;
         _scheduler.schedule(_seclateTime, AltoTiming.clockTime(DiskController.SECLATE_NANOSECONDS) - skew);
         return;
      }
      startWordTimes(0, skew);
   }

   public final void wordTime(long skew) {
      spinDisk();
      _sectorWordTime++;
      _wordTimesLeft--;
      if (_wordTimesLeft > 0) {
         _scheduler.schedule(_wordTime, AltoTiming.clockTime(wordNanoseconds()) - skew);
         _scheduler.schedule(_carry, AltoTiming.clockTime(carryNanoseconds()) - skew);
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
      _drive0.saveTo(writer);
      _drive1.saveTo(writer);
      writer.writeBool(_selectedDrive == _drive1);
      writer.writeInt(_sector);
      writer.writeInt(_sectorWordTime);
      writer.writeInt(_wordTimesLeft);
      writer.writeWord(_kstat);
      writer.writeBool(_seclate);
      writer.writeBool(_readyOneShot);
      writer.writeBool(_xferoff);
      writer.writeBool(_wdinhib);
      writer.writeBool(_wffo);
      writer.writeBool(_sendadr);
      writer.writeBool(_bitCounterEnabled);
      writer.writeBool(_wdinit);
      writer.writeBool(_wddone);
      writer.writeBool(_kdataLoaded);
      writer.writeBool(_syncWordWritten);
      writer.writeWord(_inputData);
      writer.writeWord(_kdata);
      writer.writeWord(_kadr);
      writer.writeInt(_record);
      writer.writeBool(_dataTransfer);
      writer.writeBool(_strobon);
      writer.writeBool(_restore);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _drive0.restoreFrom(reader);
      _drive1.restoreFrom(reader);
      _selectedDrive     = reader.readBool() ? _drive1 : _drive0;
      _sector            = reader.readInt();
      _sectorWordTime    = reader.readInt();
      _wordTimesLeft     = reader.readInt();
      _kstat             = reader.readWord();
      _seclate           = reader.readBool();
      _readyOneShot      = reader.readBool();
      _xferoff           = reader.readBool();
      _wdinhib           = reader.readBool();
      _wffo              = reader.readBool();
      _sendadr           = reader.readBool();
      _bitCounterEnabled = reader.readBool();
      _wdinit            = reader.readBool();
      _wddone            = reader.readBool();
      _kdataLoaded       = reader.readBool();
      _syncWordWritten   = reader.readBool();
      _inputData         = reader.readWord();
      _kdata             = reader.readWord();
      _kadr              = reader.readWord();
      _record            = reader.readInt();
      _dataTransfer      = reader.readBool();
      _strobon           = reader.readBool();
      _restore           = reader.readBool();
   }

   public void dispose() {
   }

}

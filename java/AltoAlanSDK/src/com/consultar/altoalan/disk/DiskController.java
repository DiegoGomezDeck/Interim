package com.consultar.altoalan.disk;

import com.consultar.altoalan.cpu.PriorityEncoder;
import com.consultar.altoalan.cpu.Task;
import com.consultar.altoalan.timing.Scheduler;
import com.consultar.altoalan.words.Word16;
import com.consultar.altoalan.words.Word16Field;

public class DiskController {

   private static final long        SECTOR_NANOSECONDS  = 3333333;
   private static final long        WORD_NANOSECONDS    = DiskController.SECTOR_NANOSECONDS / DiabloDrive.WORD_TIMES;
   private static final long        SECLATE_NANOSECONDS = 86000;
   private static final long        SEEK_NANOSECONDS    = 1000000;
   private static final int         SECTORS             = 12;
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
   private static final short       BUS_8_TO_14         = (short) 0376;
   private static final int         READ_ACTION         = 0;
   private static final int         CHECK_ACTION        = 1;
   private static final int         RWC_READ            = 0;
   private static final int         RWC_CHECK           = 2;
   private static final int         RWC_WRITE           = 3;
   private static final int         RECORD_SHIFT        = 2;
   private static final int         LAST_RECORD         = 3;
   private static final Word16Field A_4_TO_12           = new Word16Field(3, 9);
   private static final Word16Field A_13                = new Word16Field(2, 1);
   private static final Word16Field A_14                = new Word16Field(1, 1);
   private static final Word16Field A_15                = new Word16Field(0, 1);
   private static final Word16Field C_8_TO_9            = new Word16Field(6, 2);
   private static final Word16Field C_14                = new Word16Field(1, 1);
   private static final Word16Field XFEROFF             = new Word16Field(14, 1);
   private static final Word16Field WDINHIB             = new Word16Field(13, 1);
   private static final Word16Field BCLKSRC             = new Word16Field(12, 1);
   private static final Word16Field WFFO                = new Word16Field(11, 1);
   private static final Word16Field SENDADR             = new Word16Field(10, 1);

   private final Scheduler       _scheduler;
   private final PriorityEncoder _wakeups;
   private DiskSectorPulse       _sectorPulse;
   private DiskWordTime          _wordTime;
   private DiskSeclate           _seclateTime;
   private DiskSeekStep          _seekStep;
   private DiabloDrive           _drive0;
   private DiabloDrive           _drive1;
   private DiabloDrive           _selectedDrive;
   private int                   _sector;
   private int                   _sectorWordTime;
   private short                 _kstat;
   private boolean               _seclate;
   private boolean               _seclateEnabled;
   private boolean               _xferoff;
   private boolean               _wdinhib;
   private boolean               _bclksrc;
   private boolean               _wffo;
   private boolean               _sendadr;
   private boolean               _bitCounterEnabled;
   private boolean               _wdinit;
   private boolean               _kdataLoaded;
   private boolean               _syncWordWritten;
   private short                 _inputData;
   private short                 _kdata;
   private short                 _kadr;
   private int                   _record;
   private boolean               _dataTransfer;
   private boolean               _seeking;
   private boolean               _restore;
   private int                   _destinationCylinder;
   private long                  _seekStepNanoseconds;

   private void setKSTAT(short bits) {
      _kstat = Word16.fromInt(_kstat & 0xFFFF | bits & 0xFFFF);
   }

   private void clearKSTAT(short bits) {
      _kstat = Word16.fromInt(_kstat & 0xFFFF & ~(bits & 0xFFFF));
   }

   private void setSTSKENA() {
      _wakeups.assertWakeup(Task.KSEC);
   }

   private void nextSector() {
      _sector          = (_sector + 1) % DiskController.SECTORS;
      _kstat           = Word16.fromInt((_kstat & 0xFFFF & ~(DiskController.SECTOR_BITS & 0xFFFF)) | (_sector << DiskController.SECTOR_SHIFT));
      _sectorWordTime  = 0;
      _syncWordWritten = false;
      _inputData       = (short) 0;
      if (_selectedDrive.isLoaded()) {
         clearKSTAT(DiskController.NOTRDY);
      }
      else {
         setKSTAT(DiskController.NOTRDY);
      }
      _selectedDrive.selectSector(_sector);
   }

   private void spinDisk() {
      final short word   = _selectedDrive.read(_sectorWordTime);
      boolean     wakeup = !_seclate && !_wdinhib && !_bclksrc;
      if (!_seclate && (_wffo || _bitCounterEnabled)) {
         if (!_xferoff && isWrite()) {
            writeWord();
         }
         else if (!_xferoff) {
            _inputData = word;
         }
         wakeup = wakeup || !_wdinhib;
      }
      if (!isWrite() && !_wffo && (word & 0xFFFF) == (DiskController.SYNC_WORD & 0xFFFF)) {
         _bitCounterEnabled = true;
      }
      else if (isWrite() && _wffo && (_kdata & 0xFFFF) == (DiskController.SYNC_WORD & 0xFFFF) && !_syncWordWritten) {
         startRecordWrite();
      }
      if (wakeup) {
         _wakeups.assertWakeup(Task.KWD);
      }
   }

   private void writeWord() {
      if (_kdataLoaded) {
         _inputData   = _kdata;
         _kdataLoaded = false;
      }
      if (_syncWordWritten) {
         _selectedDrive.write(_sectorWordTime, _kdata);
      }
   }

   private void startRecordWrite() {
      _syncWordWritten = true;
      _sectorWordTime  = recordSyncWordTime();
   }

   private int recordSyncWordTime() {
      switch (_record) {
      case 0:
         return DiabloDrive.HEADER_SYNC;
      case 1:
         return DiabloDrive.LABEL_SYNC;
      case 2:
         return DiabloDrive.DATA_SYNC;
      default:
         return _sectorWordTime;
      }
   }

   private boolean isWrite() {
      return rwc() == DiskController.RWC_WRITE;
   }

   private void seek(int cylinder) {
      if (!canSeek(cylinder)) {
         setKSTAT(DiskController.SEEKFAIL);
         _seeking = false;
         return;
      }
      clearKSTAT(DiskController.SEEKFAIL);
      if (cylinder == _selectedDrive.cylinder()) {
         return;
      }
      setKSTAT(DiskController.SEEK);
      _destinationCylinder = cylinder;
      _seeking             = true;
      _seekStepNanoseconds = DiskController.SEEK_NANOSECONDS / (Math.abs(cylinder - _selectedDrive.cylinder()) + 1);
      _scheduler.schedule(_seekStep, _seekStepNanoseconds);
   }

   private boolean canSeek(int cylinder) {
      return _selectedDrive.isLoaded() && cylinder < _selectedDrive.cylinders();
   }

   private DiabloDrive drive(DiskUnit unit) {
      return unit == DiskUnit.DP0 ? _drive0 : _drive1;
   }

   private boolean isReady() {
      return _selectedDrive.isLoaded() && !_seeking;
   }

   public DiskController(Scheduler scheduler, PriorityEncoder wakeups) {
      _scheduler           = scheduler;
      _wakeups             = wakeups;
      _sectorPulse         = new DiskSectorPulse();
      _wordTime            = new DiskWordTime();
      _seclateTime         = new DiskSeclate();
      _seekStep            = new DiskSeekStep();
      _drive0              = new DiabloDrive();
      _drive1              = new DiabloDrive();
      _selectedDrive       = _drive0;
      _sector              = 0;
      _sectorWordTime      = 0;
      _kstat               = (short) 0;
      _seclate             = false;
      _seclateEnabled      = false;
      _xferoff             = true;
      _wdinhib             = true;
      _bclksrc             = false;
      _wffo                = false;
      _sendadr             = false;
      _bitCounterEnabled   = false;
      _wdinit              = false;
      _kdataLoaded         = false;
      _syncWordWritten     = false;
      _inputData           = (short) 0;
      _kdata               = (short) 0;
      _kadr                = (short) 0;
      _record              = 0;
      _dataTransfer        = false;
      _seeking             = false;
      _restore             = false;
      _destinationCylinder = 0;
      _seekStepNanoseconds = 0;
   }

   public final void loadPack(DiskUnit unit, DiskPack pack) {
      drive(unit).loadPack(pack);
   }

   public final void reset() {
      _sectorPulse.connect(this);
      _wordTime.connect(this);
      _seclateTime.connect(this);
      _seekStep.connect(this);
      setSTSKENA();
      _scheduler.schedule(_sectorPulse, 0);
   }

   public final short kstat() {
      return Word16.fromInt(_kstat & 0xFFFF | DiskController.S_4_TO_7 & 0xFFFF);
   }

   public final short kdata() {
      return _inputData;
   }

   public final void loadKDATA(short bus) {
      _kdata       = bus;
      _kdataLoaded = true;
   }

   public final void loadKADR(short bus) {
      _kadr            = Word16.fromInt(bus & 0xFFFF & (DiskController.BUS_8_TO_14 & 0xFFFF));
      _record          = 0;
      _syncWordWritten = false;
      _dataTransfer    = !DiskController.C_14.isSetIn(_kadr);
      _selectedDrive   = drive(DiskController.A_14.isSetIn(_kdata) ? DiskUnit.DP1 : DiskUnit.DP0);
      _selectedDrive.selectHead(DiskController.A_13.extractFrom(_kdata));
      if (DiskController.A_15.isSetIn(_kdata)) {
         _restore = true;
      }
   }

   public final void loadKCOMM(short bus) {
      _xferoff           = DiskController.XFEROFF.isSetIn(bus);
      _wdinhib           = DiskController.WDINHIB.isSetIn(bus);
      _bclksrc           = DiskController.BCLKSRC.isSetIn(bus);
      _wffo              = DiskController.WFFO.isSetIn(bus);
      _sendadr           = DiskController.SENDADR.isSetIn(bus);
      _bitCounterEnabled = _wffo;
      if (_wdinhib) {
         _wdinit = true;
      }
      if (_sendadr && DiskController.A_14.isSetIn(_kdata)) {
         _seeking = false;
      }
   }

   public final void clrstat() {
      clearKSTAT(DiskController.ERROR_LATCHES);
      _seclate = false;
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
   }

   public final void blockKWD() {
      _wakeups.removeWakeup(Task.KWD);
      _wdinit = false;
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
      switch (_record) {
      case 0:
         return 0;
      case 1:
         return 2;
      case 2:
         return 3;
      default:
         return 1;
      }
   }

   public final void increcno() {
      if (_record == DiskController.LAST_RECORD) {
         throw new RuntimeException("INCRECNO past the last record");
      }
      _kadr = Word16.shiftLeft(_kadr, DiskController.RECORD_SHIFT);
      _record++;
      _syncWordWritten = false;
   }

   public final boolean swrnrdy() {
      return !isReady();
   }

   public final boolean nfer() {
      return (_kstat & 0xFFFF & (DiskController.FATAL_ERRORS & 0xFFFF)) == 0 && isReady();
   }

   public final void strobe() {
      if (!_sendadr) {
         throw new RuntimeException("STROBE without SENDADR");
      }
      seek(_restore ? 0 : DiskController.A_4_TO_12.extractFrom(_kdata));
   }

   public final boolean strobon() {
      return (_kstat & 0xFFFF & (DiskController.SEEK & 0xFFFF)) != 0;
   }

   public final void disableSeclate() {
      _seclateEnabled = false;
   }

   public final void sectorPulse(long skew) {
      nextSector();
      if (strobon()) {
         _scheduler.schedule(_sectorPulse, DiskController.SECTOR_NANOSECONDS - skew);
         return;
      }
      setSTSKENA();
      _seclate        = false;
      _seclateEnabled = true;
      clearKSTAT(DiskController.DATALATE);
      _scheduler.schedule(_wordTime, DiskController.WORD_NANOSECONDS);
      _scheduler.schedule(_seclateTime, DiskController.SECLATE_NANOSECONDS);
   }

   public final void wordTime(long skew) {
      spinDisk();
      _sectorWordTime++;
      if (_sectorWordTime < DiabloDrive.WORD_TIMES) {
         _scheduler.schedule(_wordTime, DiskController.WORD_NANOSECONDS - skew);
      }
      else {
         _scheduler.schedule(_sectorPulse, skew);
      }
   }

   public final void seclate() {
      if (_seclateEnabled) {
         _seclate = true;
         setKSTAT(DiskController.DATALATE);
      }
   }

   public final void seekStep(long skew) {
      _selectedDrive.stepTowards(_destinationCylinder);
      if (_selectedDrive.cylinder() == _destinationCylinder) {
         clearKSTAT(DiskController.SEEK);
         _seeking = false;
         _restore = false;
         return;
      }
      _scheduler.schedule(_seekStep, _seekStepNanoseconds - skew);
   }

   public void dispose() {
   }

}

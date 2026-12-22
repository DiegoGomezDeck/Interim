package com.consultar.interim.trident;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.cpu.SIOBoard;
import com.consultar.interim.disk.DiskPack;
import com.consultar.interim.disk.DiskRecord;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.timing.ScheduledEvents;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.WordFIFO;

public class TridentController implements SIOBoard {

   public static final int    DRIVES                 = 8;
   private static final int   SECTORS                = 9;
   private static final long  REVOLUTION_NANOSECONDS = 16666667;
   private static final long  SECTOR_NANOSECONDS     = TridentController.REVOLUTION_NANOSECONDS / TridentController.SECTORS;
   private static final short SOFTWARE_BOOT          = (short) 0100000;
   private static final short RUN_ENABLE_OFF         = (short) 020;
   private static final short RUN_ENABLE_ON          = (short) 040;
   private static final short HEAD_OVERFLOW          = (short) 0040000;
   private static final short DEVICE_CHECK           = (short) 0020000;
   private static final short NOT_SELECTED           = (short) 0010000;
   private static final short NOT_ON_LINE            = (short) 0004000;
   private static final short NOT_READY              = (short) 0002000;
   private static final short SECTOR_OVERFLOW        = (short) 0001000;
   private static final short OUTPUT_LATE            = (short) 0000400;
   private static final short INPUT_LATE             = (short) 0000200;
   private static final short COMPARE_ERROR          = (short) 0000100;
   private static final short SECTOR_COUNT           = (short) 017;
   private static final long  DISK_WORD_NANOSECONDS  = TridentController.SECTOR_NANOSECONDS / 1120;
   private static final int   OUTPUT_WAKEUP_WORDS    = 12;
   private static final int   INPUT_WAKEUP_WORDS     = 4;
   private static final int   ALWAYS_COMPARED_WORDS  = 2;
   private static final short WAIT_FOR_SECTOR        = (short) 0100000;
   private static final short TAG_ENABLE             = (short) 010000;
   private static final short TAG_COMMAND            = (short) 060000;
   private static final short CONTROL                = (short) 0;
   private static final short SET_HEAD               = (short) 020000;
   private static final short SET_CYLINDER           = (short) 040000;
   private static final short SET_DRIVE              = (short) 060000;
   private static final short HEAD_ADDRESS           = (short) 037;
   private static final short CYLINDER_ADDRESS       = (short) 01777;
   private static final short DRIVE_ADDRESS          = (short) 017;
   private static final short HEAD_ADVANCE           = (short) 01;
   private static final short REZERO                 = (short) 02;
   private static final short HEAD_SELECT            = (short) 04;
   private static final short DEVICE_CHECK_RESET     = (short) 010;
   private static final short RESET_HEAD_REGISTER    = (short) 020;
   private static final short READ                   = (short) 0100;
   private static final short WRITE                  = (short) 0200;
   private static final short START_BIT              = (short) 1;

   private final Scheduler       _scheduler;
   private final PriorityEncoder _wakeups;
   private TridentSectorPulse    _sectorPulse;
   private TridentDrive[]        _drives = new TridentDrive[8];
   private TridentOutputFIFO     _output;
   private TridentOutputWordTime _outputWordTime;
   private WordFIFO              _input;
   private TridentReadWordTime   _readWordTime;
   private int                   _selectedDrive;
   private int                   _sector;
   private boolean               _runEnable;
   private boolean               _outputHeld;
   private boolean               _waitingForSector;
   private boolean               _waitingForEmpty;
   private boolean               _reading;
   private boolean               _readCounted;
   private int                   _readWords;
   private int                   _readIndex;
   private int                   _record;
   private int                   _comparedWords;
   private boolean               _compareDone;
   private boolean               _inputLate;
   private boolean               _compareError;
   private boolean               _writing;
   private boolean               _writeCounted;
   private boolean               _writeStarted;
   private int                   _writeWords;
   private int                   _writeIndex;
   private boolean               _outputLate;
   private boolean               _sectorOverflow;

   private boolean selectsADrive() {
      return _selectedDrive < TridentController.DRIVES;
   }

   private boolean isNotOnline() {
      return !selectsADrive() || _drives[_selectedDrive].isNotOnline();
   }

   private boolean isNotReady() {
      return !selectsADrive() || _drives[_selectedDrive].isNotReady();
   }

   private int flag(boolean condition, short bit) {
      return condition ? bit & 0xFFFF : 0;
   }

   private void stop() {
      _runEnable       = false;
      _waitingForEmpty = false;
      _reading         = false;
      _readCounted     = false;
      _writing         = false;
      _writeCounted    = false;
      _writeStarted    = false;
      _output.clear();
      resetInputAndErrors();
      _wakeups.removeWakeup(Task.TRIDENT_OUTPUT);
      _wakeups.removeWakeup(Task.TRIDENT_INPUT);
   }

   private void updateOutputWakeup() {
      if (!_waitingForSector && !_waitingForEmpty && _output.count() <= TridentController.OUTPUT_WAKEUP_WORDS) {
         _wakeups.assertWakeup(Task.TRIDENT_OUTPUT);
      }
      else {
         _wakeups.removeWakeup(Task.TRIDENT_OUTPUT);
      }
   }

   private void startOutput() {
      if (!_outputHeld && !_writeStarted && _output.count() == 1 && !_scheduler.isWaiting(_outputWordTime)) {
         _outputWordTime.connect(this);
         _scheduler.schedule(_outputWordTime, AltoTiming.clockTime(TridentController.DISK_WORD_NANOSECONDS));
      }
   }

   private void releaseOutput() {
      if (_outputHeld && !_output.isEmpty()) {
         _outputHeld = false;
         _outputWordTime.connect(this);
         _scheduler.reschedule(_outputWordTime, AltoTiming.clockTime(TridentController.DISK_WORD_NANOSECONDS));
      }
   }

   private void executeTag(short tag) {
      if ((tag & 0xFFFF & (TridentController.WAIT_FOR_SECTOR & 0xFFFF)) != 0) {
         _outputHeld = true;
      }
      if ((tag & 0xFFFF & (TridentController.TAG_ENABLE & 0xFFFF)) == 0) {
         return;
      }
      final short command = (short) (tag & 0xFFFF & (TridentController.TAG_COMMAND & 0xFFFF));
      if ((command & 0xFFFF) == (TridentController.SET_DRIVE & 0xFFFF)) {
         selectDrive(tag & 0xFFFF & (TridentController.DRIVE_ADDRESS & 0xFFFF));
      }
      if (!selectsADrive()) {
         return;
      }
      if ((command & 0xFFFF) == (TridentController.SET_HEAD & 0xFFFF)) {
         _drives[_selectedDrive].setHead(tag & 0xFFFF & (TridentController.HEAD_ADDRESS & 0xFFFF));
      }
      if ((command & 0xFFFF) == (TridentController.SET_CYLINDER & 0xFFFF)) {
         _drives[_selectedDrive].setCylinder(tag & 0xFFFF & (TridentController.CYLINDER_ADDRESS & 0xFFFF));
      }
      if ((command & 0xFFFF) == (TridentController.CONTROL & 0xFFFF)) {
         executeControl(tag);
      }
   }

   private void executeControl(short tag) {
      final TridentDrive drive = _drives[_selectedDrive];
      if ((tag & 0xFFFF & (TridentController.HEAD_ADVANCE & 0xFFFF)) != 0) {
         drive.advanceHead();
      }
      if ((tag & 0xFFFF & (TridentController.REZERO & 0xFFFF)) != 0) {
         drive.rezero();
      }
      if ((tag & 0xFFFF & (TridentController.HEAD_SELECT & 0xFFFF)) != 0) {
         drive.selectHead();
      }
      if ((tag & 0xFFFF & (TridentController.DEVICE_CHECK_RESET & 0xFFFF)) != 0) {
         drive.resetDeviceCheck();
      }
      if ((tag & 0xFFFF & (TridentController.RESET_HEAD_REGISTER & 0xFFFF)) != 0) {
         drive.resetHeadRegister();
      }
      if ((tag & 0xFFFF & (TridentController.READ & 0xFFFF)) != 0 && drive.startTransfer()) {
         startRead();
      }
      if ((tag & 0xFFFF & (TridentController.WRITE & 0xFFFF)) != 0 && drive.startTransfer()) {
         startWrite();
      }
   }

   private int writeGapWords() {
      return _record == 0 ? TridentController.FIRST_WRITE_GAP_WORDS : TridentController.NEXT_WRITE_GAP_WORDS;
   }

   private int startBitGapWords() {
      final int readGapWords = _record == 0 ? TridentController.FIRST_READ_GAP_WORDS : TridentController.NEXT_READ_GAP_WORDS;
      return readGapWords > writeGapWords() ? readGapWords : writeGapWords();
   }

   private int wordsToCount(int gapWords) {
      return gapWords + 1;
   }

   private int wordsToTheFirstDataWord() {
      return 2;
   }

   private void takeData(short word, long skew) {
      if (_reading) {
         _readWords   = wordsWithinTheRecord((word & 0xFFFF) - 1);
         _readCounted = true;
         _readWordTime.connect(this);
         _scheduler.reschedule(_readWordTime, wordsToTheFirstDataWord() * AltoTiming.clockTime(TridentController.DISK_WORD_NANOSECONDS) - skew);
      }
      else if (_writing && !_writeCounted) {
         _writeWords   = wordsWithinTheRecord((word & 0xFFFF) - 1);
         _writeCounted = true;
      }
      else if (_writing && !_writeStarted) {
         takeStartBit(word);
      }
      else if (_writeStarted) {
         writeWord(word);
      }
   }

   private int wordsWithinTheRecord(int words) {
      final int recordWords = _record <= DiskRecord.DATA.getValue() ? TridentDrive.wordsOf(DiskRecord.forValue(_record)) : 0;
      return words < recordWords ? words : recordWords;
   }

   private void takeStartBit(short word) {
      _writeStarted = (word & 0xFFFF) == (TridentController.START_BIT & 0xFFFF);
      if (_writeStarted && _writeWords <= 0) {
         endWrite();
      }
   }

   private void startWrite() {
      _writing      = true;
      _writeCounted = false;
      _writeStarted = false;
      _writeIndex   = 0;
   }

   private void writeWord(short word) {
      _drives[_selectedDrive].write(_sector, DiskRecord.forValue(_record), _writeIndex, word);
      _writeIndex++;
      _writeWords--;
      if (_writeWords <= 0) {
         endWrite();
      }
   }

   private void endWrite() {
      _writing      = false;
      _writeCounted = false;
      _writeStarted = false;
      _record++;
   }

   private void startRead() {
      _reading       = true;
      _readCounted   = false;
      _readWords     = 0;
      _readIndex     = 0;
      _comparedWords = 0;
      _compareDone   = false;
   }

   private void readWord() {
      final short word = _drives[_selectedDrive].read(_sector, DiskRecord.forValue(_record), _readIndex);
      loadInput(word);
      if (!_output.isEmpty() && !_output.isTag() && (!_compareDone || _comparedWords < TridentController.ALWAYS_COMPARED_WORDS)) {
         compare(word);
      }
   }

   private void compare(short word) {
      final short expected = _output.take();
      if ((expected & 0xFFFF) == 0) {
         _compareDone = true;
      }
      else if ((expected & 0xFFFF) != (word & 0xFFFF)) {
         _compareError = true;
      }
      _comparedWords++;
      updateOutputWakeup();
   }

   private void endRead() {
      _reading = false;
      _record++;
      if (!_output.isEmpty() && !_outputHeld) {
         _scheduler.reschedule(_outputWordTime, AltoTiming.clockTime(TridentController.DISK_WORD_NANOSECONDS));
      }
   }

   private void loadInput(short word) {
      if (_input.isFull()) {
         _inputLate = true;
         return;
      }
      _input.load(word);
      updateInputWakeup();
   }

   private void updateInputWakeup() {
      if (_input.count() >= TridentController.INPUT_WAKEUP_WORDS) {
         _wakeups.assertWakeup(Task.TRIDENT_INPUT);
      }
      else {
         _wakeups.removeWakeup(Task.TRIDENT_INPUT);
      }
   }

   public static final int ECC_WORDS             = 4;
   public static final int FIRST_WRITE_GAP_WORDS = 22;
   public static final int NEXT_WRITE_GAP_WORDS  = 7;
   public static final int FIRST_READ_GAP_WORDS  = 22;
   public static final int NEXT_READ_GAP_WORDS   = 7;

   public TridentController(Scheduler scheduler, PriorityEncoder wakeups) {
      _scheduler        = scheduler;
      _wakeups          = wakeups;
      _sectorPulse      = new TridentSectorPulse();
      _output           = new TridentOutputFIFO();
      _outputWordTime   = new TridentOutputWordTime();
      _input            = new WordFIFO();
      _readWordTime     = new TridentReadWordTime();
      _selectedDrive    = 0;
      _sector           = 0;
      _runEnable        = false;
      _outputHeld       = false;
      _waitingForSector = false;
      _waitingForEmpty  = false;
      _reading          = false;
      _readCounted      = false;
      _readWords        = 0;
      _readIndex        = 0;
      _record           = 0;
      _comparedWords    = 0;
      _compareDone      = false;
      _inputLate        = false;
      _compareError     = false;
      _writing          = false;
      _writeCounted     = false;
      _writeStarted     = false;
      _writeWords       = 0;
      _writeIndex       = 0;
      _outputLate       = false;
      _sectorOverflow   = false;
      for (int drive = 0; drive < TridentController.DRIVES; drive++) {
         _drives[drive] = new TridentDrive(scheduler);
      }
   }

   public void dispose() {
      for (int drive = 0; drive < TridentController.DRIVES; drive++) {
         if (_drives[drive] != null) {
            _drives[drive].dispose();
         }
      }
   }

   public final void reset() {
      _selectedDrive = 0;
      _sector        = 0;
      _runEnable     = false;
      _sectorPulse.connect(this);
      _scheduler.schedule(_sectorPulse, 0);
   }

   public final void loadPack(int drive, DiskPack pack) {
      _drives[drive].loadPack(pack);
   }

   public final TridentDrive drive(int drive) {
      return _drives[drive];
   }

   public final void selectDrive(int drive) {
      _selectedDrive = drive;
   }

   public final boolean isRunEnabled() {
      return _runEnable;
   }

   @Override
   public void startf(short bus) {
      if ((bus & 0xFFFF & (TridentController.SOFTWARE_BOOT & 0xFFFF | TridentController.RUN_ENABLE_OFF & 0xFFFF)) != 0) {
         stop();
      }
      if ((bus & 0xFFFF & (TridentController.RUN_ENABLE_ON & 0xFFFF)) != 0) {
         _runEnable        = true;
         _waitingForSector = false;
         _wakeups.assertWakeup(Task.TRIDENT_OUTPUT);
      }
   }

   public final void sectorPulse(long skew) {
      _scheduler.schedule(_sectorPulse, AltoTiming.clockTime(TridentController.SECTOR_NANOSECONDS) - skew);
      if (isNotOnline()) {
         return;
      }
      _sector = (_sector + 1) % TridentController.SECTORS;
      _record = 0;
      if (_writing) {
         _sectorOverflow = true;
      }
      if (_runEnable && !isNotReady()) {
         _waitingForSector = false;
         _wakeups.assertWakeup(Task.TRIDENT_OUTPUT);
      }
      releaseOutput();
   }

   public final short status() {
      final boolean headOverflow = selectsADrive() && _drives[_selectedDrive].hasHeadOverflow();
      final boolean deviceCheck  = selectsADrive() && _drives[_selectedDrive].hasDeviceCheck();
      return Word16.fromInt(flag(headOverflow, TridentController.HEAD_OVERFLOW) | flag(deviceCheck, TridentController.DEVICE_CHECK)
            | flag(!selectsADrive(), TridentController.NOT_SELECTED) | flag(isNotOnline(), TridentController.NOT_ON_LINE)
            | flag(isNotReady(), TridentController.NOT_READY) | flag(_sectorOverflow, TridentController.SECTOR_OVERFLOW)
            | flag(_outputLate, TridentController.OUTPUT_LATE) | flag(_inputLate, TridentController.INPUT_LATE)
            | flag(_compareError, TridentController.COMPARE_ERROR) | (_sector & (TridentController.SECTOR_COUNT & 0xFFFF)));
   }

   public final void loadTag(short word) {
      if (!_runEnable) {
         return;
      }
      _output.loadTag(word);
      startOutput();
      updateOutputWakeup();
   }

   public final void loadData(short word) {
      if (!_runEnable) {
         return;
      }
      _output.loadData(word);
      startOutput();
      updateOutputWakeup();
   }

   public final void outputWordTime(long skew) {
      if (_output.isEmpty() && !_writeStarted) {
         return;
      }
      if (_reading && _readCounted) {
         return;
      }
      if (_writeStarted && _output.isEmpty()) {
         _outputLate = true;
         endWrite();
         return;
      }
      final boolean wasTransferring = _reading || _writing;
      final boolean wasWriting      = _writing;
      final boolean isTag           = _output.isTag();
      final short   word            = _output.take();
      if (!isTag) {
         takeData(word, skew);
      }
      else if (!_reading && !_writing) {
         executeTag(word);
      }
      if (_output.isEmpty()) {
         _waitingForEmpty = false;
      }
      if (!wasTransferring && _writing) {
         _scheduler.schedule(_outputWordTime, wordsToCount(writeGapWords()) * AltoTiming.clockTime(TridentController.DISK_WORD_NANOSECONDS) - skew);
      }
      else if (!wasTransferring && _reading) {
         _scheduler.schedule(_outputWordTime,
                             wordsToCount(startBitGapWords()) * AltoTiming.clockTime(TridentController.DISK_WORD_NANOSECONDS) - skew);
      }
      else if (wasWriting && !_writing) {
         _scheduler.schedule(_outputWordTime,
                             wordsToCount(TridentController.ECC_WORDS) * AltoTiming.clockTime(TridentController.DISK_WORD_NANOSECONDS) - skew);
      }
      else if (_writeStarted || (!_output.isEmpty() && !_outputHeld)) {
         _scheduler.schedule(_outputWordTime, AltoTiming.clockTime(TridentController.DISK_WORD_NANOSECONDS) - skew);
      }
      updateOutputWakeup();
   }

   public final void readWordTime(long skew) {
      if (!_reading) {
         return;
      }
      if (_readWords > 0) {
         readWord();
      }
      else {
         loadInput((short) 0);
      }
      _readIndex++;
      _readWords--;
      if (_readWords > -TridentController.ECC_WORDS) {
         _scheduler.schedule(_readWordTime, AltoTiming.clockTime(TridentController.DISK_WORD_NANOSECONDS) - skew);
      }
      else {
         endRead();
      }
   }

   public final int inputCount() {
      return _input.count();
   }

   public final short takeInput() {
      if (_input.isEmpty()) {
         return (short) 0;
      }
      final short word = _input.take();
      updateInputWakeup();
      return word;
   }

   public final void waitForSector() {
      _waitingForSector = true;
      _wakeups.removeWakeup(Task.TRIDENT_OUTPUT);
   }

   public final void waitForEmpty() {
      if (!_output.isEmpty()) {
         _waitingForEmpty = true;
         _wakeups.removeWakeup(Task.TRIDENT_OUTPUT);
      }
   }

   public final void resetInputAndErrors() {
      _input.clear();
      _inputLate      = false;
      _compareError   = false;
      _outputLate     = false;
      _sectorOverflow = false;
      updateInputWakeup();
      if (selectsADrive()) {
         _drives[_selectedDrive].resetErrors();
      }
   }

   public final void blockOutput() {
      _wakeups.removeWakeup(Task.TRIDENT_OUTPUT);
   }

   public final void blockInput() {
      _wakeups.removeWakeup(Task.TRIDENT_INPUT);
   }

   public final void addEventsTo(ScheduledEvents events) {
      events.add(_sectorPulse);
      events.add(_outputWordTime);
      events.add(_readWordTime);
      for (int drive = 0; drive < TridentController.DRIVES; drive++) {
         _drives[drive].addEventsTo(events);
      }
   }

   public final void saveTo(SnapshotWriter writer) {
      for (int drive = 0; drive < TridentController.DRIVES; drive++) {
         _drives[drive].saveTo(writer);
      }
      _output.saveTo(writer);
      writer.writeFIFO(_input);
      writer.writeInt(_selectedDrive);
      writer.writeInt(_sector);
      writer.writeBool(_runEnable);
      writer.writeBool(_outputHeld);
      writer.writeBool(_waitingForSector);
      writer.writeBool(_waitingForEmpty);
      writer.writeBool(_reading);
      writer.writeBool(_readCounted);
      writer.writeInt(_readWords);
      writer.writeInt(_readIndex);
      writer.writeInt(_record);
      writer.writeInt(_comparedWords);
      writer.writeBool(_compareDone);
      writer.writeBool(_inputLate);
      writer.writeBool(_compareError);
      writer.writeBool(_writing);
      writer.writeBool(_writeCounted);
      writer.writeBool(_writeStarted);
      writer.writeInt(_writeWords);
      writer.writeInt(_writeIndex);
      writer.writeBool(_outputLate);
      writer.writeBool(_sectorOverflow);
   }

   public final void restoreFrom(SnapshotReader reader) {
      for (int drive = 0; drive < TridentController.DRIVES; drive++) {
         _drives[drive].restoreFrom(reader);
      }
      _output.restoreFrom(reader);
      reader.readFIFO(_input);
      _selectedDrive    = reader.readInt();
      _sector           = reader.readInt();
      _runEnable        = reader.readBool();
      _outputHeld       = reader.readBool();
      _waitingForSector = reader.readBool();
      _waitingForEmpty  = reader.readBool();
      _reading          = reader.readBool();
      _readCounted      = reader.readBool();
      _readWords        = reader.readInt();
      _readIndex        = reader.readInt();
      _record           = reader.readInt();
      _comparedWords    = reader.readInt();
      _compareDone      = reader.readBool();
      _inputLate        = reader.readBool();
      _compareError     = reader.readBool();
      _writing          = reader.readBool();
      _writeCounted     = reader.readBool();
      _writeStarted     = reader.readBool();
      _writeWords       = reader.readInt();
      _writeIndex       = reader.readInt();
      _outputLate       = reader.readBool();
      _sectorOverflow   = reader.readBool();
      _sectorPulse.connect(this);
      _outputWordTime.connect(this);
      _readWordTime.connect(this);
   }

}

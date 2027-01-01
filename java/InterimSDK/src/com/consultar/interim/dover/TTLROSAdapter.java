package com.consultar.interim.dover;

import com.consultar.interim.orbit.BandBuffer;
import com.consultar.interim.orbit.EIPInterface;
import com.consultar.interim.orbit.ROSStatusWords;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Conversions;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class TTLROSAdapter extends ROSStatusWords {

   private static final int         BUFFER_RESET       = 0;
   private static final int         SET_SCALES         = 1;
   private static final int         SET_BIT_CLOCK      = 2;
   private static final int         SET_MOTOR_SPEED    = 3;
   private static final int         SET_LINE_SYNC      = 4;
   private static final int         SET_PAGE_SYNC      = 5;
   private static final int         EXTERNAL_COMMAND_1 = 6;
   private static final int         SET_VIDEO_GATE     = 7;
   private static final int         ROS_WORD           = 0;
   private static final int         COMMAND_WORD       = 1;
   private static final int         BIT_CLOCK_WORD     = 2;
   private static final int         MOTOR_SPEED_WORD   = 3;
   private static final int         LINE_SYNC_WORD     = 4;
   private static final int         PAGE_SYNC_WORD     = 5;
   private static final int         EXTERNAL_WORD      = 6;
   private static final int         VIDEO_GATE_WORD    = 7;
   private static final int         SCALE_STATUS_SHIFT = 12;
   private static final int         EXTEND_VIDEO       = 040;
   private static final int         TEST_PAGE_SYNC     = 010;
   private static final int         COMMAND_LOCAL      = 04;
   private static final int         COMMAND_BEAM_ON    = 02;
   private static final int         TEST_MODE          = 01;
   private static final int         STATUS_BIT_1       = 040000;
   private static final int         PRINT_MODE         = TTLROSAdapter.STATUS_BIT_1;
   private static final int         STATUS_BIT_2       = 020000;
   private static final int         STATUS_BIT_3       = 010000;
   private static final int         BUFFER_UNDERFLOW   = TTLROSAdapter.STATUS_BIT_2;
   private static final int         PACKETS_OK         = TTLROSAdapter.STATUS_BIT_3;
   private static final int         FIRST_ENGINE_WORD  = 8;
   private static final int         SEND_VIDEO         = 0100000;
   private static final int         DELAY_BASE         = 4096;
   private static final int         DOVER_I_LINES      = 4;
   private static final int         NO_PAGE_SYNC       = -1;
   private static final int         NO_VIDEO           = -1;
   private static final int         LINE_COUNT         = 017;
   private static final int         LINE_COUNT_SHIFT   = 12;
   private static final int         SCANLINE_WORDS     = BandBuffer.SCANLINE_WORDS;
   private static final Word16Field CODE               = new Word16Field(12, 4);
   private static final Word16Field ARGUMENT           = new Word16Field(0, 12);
   private static final Word16Field BIT_SCALE          = new Word16Field(9, 3);
   private static final Word16Field MOTOR_SCALE        = new Word16Field(6, 3);

   private final PrintingEngine _engine;
   private final Scheduler      _scheduler;
   private final ScanLineTiming _timing;
   private ROSLineSync          _lineSync;
   private NoEIP                _noEIP;
   private EIPInterface         _eip;
   private NoSheetObserver      _noSheetObserver;
   private SheetObserver        _sheetObserver;
   private short                _lastCommand;
   private boolean              _bufferUnderflow;
   private boolean              _packetsOK;
   private int                  _scales;
   private int                  _bitClock;
   private int                  _motorSpeed;
   private int                  _lineSyncDelay;
   private int                  _pageSyncDelay;
   private int                  _videoGate;
   private int                  _scanLine;
   private int                  _videoLine;
   private short                _lastData;

   private void connectEvents() {
      _lineSync.connect(this);
   }

   private int scaleBit(int scale, int statusBit) {
      return (_scales & scale) != 0 ? statusBit : 0;
   }

   private void externalCommand1(int argument) {
      final boolean printing = _engine.printMode();
      _engine.externalCommand1(argument);
      if (!printing && _engine.printMode()) {
         scheduleLineSync();
      }
   }

   private void scheduleLineSync() {
      _scheduler.schedule(_lineSync, _timing.scanLineNanoseconds());
   }

   private boolean sendVideo() {
      return _videoLine != TTLROSAdapter.NO_VIDEO;
   }

   private int lineCount() {
      return Conversions
            .lowIntOf((_scheduler.cycles() * AltoTiming.NOMINAL_CYCLE_NANOSECONDS / _timing.scanLineNanoseconds()) & TTLROSAdapter.LINE_COUNT);
   }

   private int videoStart() {
      return TTLROSAdapter.DOVER_I_LINES * (TTLROSAdapter.DELAY_BASE - _pageSyncDelay);
   }

   private int videoGateLines() {
      return TTLROSAdapter.DOVER_I_LINES * (TTLROSAdapter.DELAY_BASE - _videoGate);
   }

   private void startEngineCycle() {
      _scanLine = 0;
      if (_engine.feedsSheet()) {
         _sheetObserver.sheetFed(_scheduler.cycles());
      }
   }

   private void countVideoLine() {
      if (_scanLine == videoStart()) {
         _videoLine = 0;
         _engine.videoOn(_bitClock);
      }
      else if (_videoLine != TTLROSAdapter.NO_VIDEO) {
         _videoLine++;
      }
      if (_videoLine == videoGateLines()) {
         _videoLine = TTLROSAdapter.NO_VIDEO;
         _engine.videoOff();
      }
   }

   private void video() {
      for (int word = _eip.fa(); word < TTLROSAdapter.SCANLINE_WORDS; word++) {
         _engine.video(_videoLine, word, videoData());
      }
   }

   private short videoData() {
      if (_eip.slotTake()) {
         _lastData = _eip.outputData();
      }
      else {
         _bufferUnderflow = true;
      }
      return _lastData;
   }

   public TTLROSAdapter(PrintingEngine engine, Scheduler scheduler, ScanLineTiming timing) {
      super();
      _engine          = engine;
      _scheduler       = scheduler;
      _timing          = timing;
      _lineSync        = new ROSLineSync();
      _noEIP           = new NoEIP();
      _eip             = _noEIP;
      _noSheetObserver = new NoSheetObserver();
      _sheetObserver   = _noSheetObserver;
      _lastCommand     = (short) 0;
      _bufferUnderflow = false;
      _packetsOK       = false;
      _scales          = 0;
      _bitClock        = 0;
      _motorSpeed      = 0;
      _lineSyncDelay   = 0;
      _pageSyncDelay   = 0;
      _videoGate       = 0;
      _scanLine        = TTLROSAdapter.NO_PAGE_SYNC;
      _videoLine       = TTLROSAdapter.NO_VIDEO;
      _lastData        = (short) 0;
   }

   public final void reset() {
      connectEvents();
   }

   public final void connect(EIPInterface eip) {
      _eip = eip;
   }

   public final void connect(SheetObserver sheetObserver) {
      _sheetObserver = sheetObserver;
   }

   public final boolean isPrinting() {
      return _engine.printMode();
   }

   @Override
   public void command(short word) {
      final int argument = TTLROSAdapter.ARGUMENT.extractFrom(word);
      _lastCommand = word;
      switch (TTLROSAdapter.CODE.extractFrom(word)) {
      case TTLROSAdapter.BUFFER_RESET:
         _bufferUnderflow = false;
         _packetsOK = true;
         break;
      case TTLROSAdapter.SET_SCALES:
         _scales = argument;
         break;
      case TTLROSAdapter.SET_BIT_CLOCK:
         _bitClock = argument;
         break;
      case TTLROSAdapter.SET_MOTOR_SPEED:
         _motorSpeed = argument;
         break;
      case TTLROSAdapter.SET_LINE_SYNC:
         _lineSyncDelay = argument;
         break;
      case TTLROSAdapter.SET_PAGE_SYNC:
         _pageSyncDelay = argument;
         break;
      case TTLROSAdapter.EXTERNAL_COMMAND_1:
         externalCommand1(argument);
         break;
      case TTLROSAdapter.SET_VIDEO_GATE:
         _videoGate = argument;
         break;
      default:
         break;
      }
   }

   @Override
   public short statusWord(int word) {
      if (word >= TTLROSAdapter.FIRST_ENGINE_WORD) {
         return _engine.statusWord(word);
      }
      switch (word) {
      case TTLROSAdapter.ROS_WORD:
         return Word16.fromInt((sendVideo() ? TTLROSAdapter.SEND_VIDEO : 0) | (_engine.printMode() ? TTLROSAdapter.PRINT_MODE : 0));
      case TTLROSAdapter.COMMAND_WORD:
         return _lastCommand;
      case TTLROSAdapter.BIT_CLOCK_WORD:
         return Word16.fromInt(TTLROSAdapter.BIT_SCALE.extractFrom(Word16.fromInt(_scales)) << TTLROSAdapter.SCALE_STATUS_SHIFT | _bitClock);
      case TTLROSAdapter.MOTOR_SPEED_WORD:
         return Word16.fromInt(TTLROSAdapter.MOTOR_SCALE.extractFrom(Word16.fromInt(_scales)) << TTLROSAdapter.SCALE_STATUS_SHIFT | _motorSpeed);
      case TTLROSAdapter.LINE_SYNC_WORD:
         return Word16.fromInt(scaleBit(TTLROSAdapter.EXTEND_VIDEO, TTLROSAdapter.STATUS_BIT_2)
               | scaleBit(TTLROSAdapter.TEST_PAGE_SYNC, TTLROSAdapter.STATUS_BIT_3) | _lineSyncDelay);
      case TTLROSAdapter.PAGE_SYNC_WORD:
         return Word16.fromInt(scaleBit(TTLROSAdapter.COMMAND_LOCAL, TTLROSAdapter.STATUS_BIT_1)
               | scaleBit(TTLROSAdapter.COMMAND_BEAM_ON, TTLROSAdapter.STATUS_BIT_2) | scaleBit(TTLROSAdapter.TEST_MODE, TTLROSAdapter.STATUS_BIT_3)
               | _pageSyncDelay);
      case TTLROSAdapter.EXTERNAL_WORD:
         return Word16.fromInt((_bufferUnderflow ? TTLROSAdapter.BUFFER_UNDERFLOW : 0) | (_packetsOK ? TTLROSAdapter.PACKETS_OK : 0));
      case TTLROSAdapter.VIDEO_GATE_WORD:
         return Word16.fromInt(lineCount() << TTLROSAdapter.LINE_COUNT_SHIFT | _videoGate);
      default:
         return (short) 0;
      }
   }

   public final void lineSync() {
      if (_engine.scanLine()) {
         startEngineCycle();
      }
      else if (_scanLine != TTLROSAdapter.NO_PAGE_SYNC) {
         _scanLine++;
      }
      countVideoLine();
      if (sendVideo()) {
         video();
      }
      if (_engine.printMode()) {
         scheduleLineSync();
      }
      else {
         _scanLine  = TTLROSAdapter.NO_PAGE_SYNC;
         _videoLine = TTLROSAdapter.NO_VIDEO;
      }
   }

   public final void registerEvents() {
      _scheduler.add("ROS line sync", _lineSync);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeWord("lastCommand", _lastCommand);
      writer.writeBool("bufferUnderflow", _bufferUnderflow);
      writer.writeBool("packetsOK", _packetsOK);
      writer.writeInt("scales", _scales);
      writer.writeInt("bitClock", _bitClock);
      writer.writeInt("motorSpeed", _motorSpeed);
      writer.writeInt("lineSyncDelay", _lineSyncDelay);
      writer.writeInt("pageSyncDelay", _pageSyncDelay);
      writer.writeInt("videoGate", _videoGate);
      writer.writeInt("scanLine", _scanLine);
      writer.writeInt("videoLine", _videoLine);
      writer.writeWord("lastData", _lastData);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _lastCommand     = reader.readWord("lastCommand", _lastCommand);
      _bufferUnderflow = reader.readBool("bufferUnderflow", _bufferUnderflow);
      _packetsOK       = reader.readBool("packetsOK", _packetsOK);
      _scales          = reader.readInt("scales", _scales);
      _bitClock        = reader.readInt("bitClock", _bitClock);
      _motorSpeed      = reader.readInt("motorSpeed", _motorSpeed);
      _lineSyncDelay   = reader.readInt("lineSyncDelay", _lineSyncDelay);
      _pageSyncDelay   = reader.readInt("pageSyncDelay", _pageSyncDelay);
      _videoGate       = reader.readInt("videoGate", _videoGate);
      _scanLine        = reader.readInt("scanLine", _scanLine);
      _videoLine       = reader.readInt("videoLine", _videoLine);
      _lastData        = reader.readWord("lastData", _lastData);
      connectEvents();
   }

}

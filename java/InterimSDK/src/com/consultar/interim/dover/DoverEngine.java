package com.consultar.interim.dover;

import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.words.Word16;

public class DoverEngine implements PrintingEngine {

   private static final int LS4              = 0200;
   private static final int LASER_ON         = 020;
   private static final int READY_TEMP       = 04;
   private static final int AC_MONITOR       = 02000;
   private static final int LS24_AND_LS31    = 04;
   private static final int SPECIAL_0_TO_15  = 8;
   private static final int SPECIAL_16_TO_31 = 9;
   private static final int PRINT_REQUEST    = 1;
   private static final int BEFORE_CS5       = 375;
   private static final int CYCLE_SCAN_LINES = PrintedPage.SCANLINES;
   private static final int COUNT_H_LINE     = 3136;
   private static final int COUNT_H          = 010000;
   private static final int RUNOUT_CYCLES    = 8;
   private static final int CLOCK_BASE       = 4096;
   private static final int BITS_PER_CLOCK   = 4;
   private static final int TENTHS           = 10;
   private static final int SCAN_TENTHS      = 117;
   private static final int STATES           = 4;

   private DoverIdle          _idle;
   private DoverColdStart     _coldStart;
   private DoverInnerLoop     _innerLoop;
   private DoverRunout        _runout;
   private NoPageSink         _noPageSink;
   private PageSink           _pageSink;
   private PrintedPage        _page;
   private DoverEngineState[] _states = new DoverEngineState[4];
   private DoverEngineState   _state;
   private int                _externalCommand1;
   private boolean            _printMode;
   private int                _scanLine;
   private boolean            _sheetRequested;
   private boolean            _countH;
   private int                _runoutCycles;
   private boolean            _videoOn;
   private boolean            _cycleEnded;
   private boolean            _cycleFedSheet;

   private void endSheet() {
      if (_cycleFedSheet) {
         _pageSink.pagePrinted(_page);
      }
      _page.clear();
      _cycleEnded = false;
   }

   private int bitsPerInch(int bitClock) {
      final int bitsInTenths = DoverEngine.BITS_PER_CLOCK * (DoverEngine.CLOCK_BASE - bitClock) * DoverEngine.TENTHS;
      return (2 * bitsInTenths + DoverEngine.SCAN_TENTHS) / (2 * DoverEngine.SCAN_TENTHS);
   }

   private void holdPage() {
      if (_page == null) {
         _page = new PrintedPage();
      }
   }

   private int stateNumber() {
      int number = 0;
      while (_states[number] != _state) {
         number++;
      }
      return number;
   }

   private DoverEngineState stateNumbered(int number) {
      if (number < 0 || number >= DoverEngine.STATES) {
         throw new RuntimeException("the snapshot has no state " + String.valueOf(number) + " of a DoverEngine");
      }
      return _states[number];
   }

   private void savePageTo(SnapshotWriter writer) {
      writer.writeBool("holdsPage", holdsPage());
      if (holdsPage()) {
         writer.openSection("page");
         _page.saveTo(writer);
         writer.closeSection();
      }
   }

   private void restorePageFrom(SnapshotReader reader) {
      if (reader.readBool("holdsPage", holdsPage())) {
         holdPage();
         reader.openSection("page");
         _page.restoreFrom(reader);
         reader.closeSection();
      }
      else {
         if (_page != null) {
            _page.dispose();
         }
         _page = null;
      }
   }

   public DoverEngine() {
      _idle             = new DoverIdle();
      _coldStart        = new DoverColdStart();
      _innerLoop        = new DoverInnerLoop();
      _runout           = new DoverRunout();
      _noPageSink       = new NoPageSink();
      _pageSink         = _noPageSink;
      _page             = null;
      _state            = _idle;
      _externalCommand1 = 0;
      _printMode        = false;
      _scanLine         = 0;
      _sheetRequested   = false;
      _countH           = false;
      _runoutCycles     = 0;
      _videoOn          = false;
      _cycleEnded       = false;
      _cycleFedSheet    = false;
      _states[0]        = _idle;
      _states[1]        = _coldStart;
      _states[2]        = _innerLoop;
      _states[3]        = _runout;
   }

   public void dispose() {
      if (_page != null) {
         _page.dispose();
      }
   }

   public final void connect(PageSink pageSink) {
      _pageSink = pageSink;
   }

   @Override
   public void externalCommand1(int value) {
      if ((_externalCommand1 & DoverEngine.PRINT_REQUEST) == 0 && (value & DoverEngine.PRINT_REQUEST) != 0) {
         _state.printRequest(this);
      }
      _externalCommand1 = value;
   }

   @Override
   public boolean printMode() {
      return _printMode;
   }

   @Override
   public boolean scanLine() {
      if (!_printMode) {
         return false;
      }
      if (_scanLine >= DoverEngine.COUNT_H_LINE && _state.feedsSheet()) {
         _countH = true;
      }
      _scanLine++;
      if (_scanLine == DoverEngine.CYCLE_SCAN_LINES) {
         _scanLine      = 0;
         _countH        = false;
         _cycleEnded    = true;
         _cycleFedSheet = _state.feedsSheet();
         if (!_videoOn) {
            endSheet();
         }
         _state.endOfCycle(this);
         _sheetRequested = false;
      }
      return _scanLine == 0;
   }

   @Override
   public boolean feedsSheet() {
      return _state.feedsSheet();
   }

   @Override
   public void videoOn(int bitClock) {
      if (_printMode) {
         _videoOn = true;
         _page.setBitsPerInch(bitsPerInch(bitClock));
      }
   }

   @Override
   public void video(int scanLine, int word, short data) {
      if (_printMode) {
         _page.setWord(scanLine, word, data);
      }
   }

   @Override
   public void videoOff() {
      _videoOn = false;
      if (_cycleEnded) {
         endSheet();
      }
   }

   public final void coldStart() {
      holdPage();
      _printMode = true;
      _scanLine  = -DoverEngine.BEFORE_CS5;
      _state     = _coldStart;
   }

   public final void requestSheet() {
      _sheetRequested = true;
   }

   public final boolean sheetRequested() {
      return _sheetRequested;
   }

   public final void innerLoop() {
      _state = _innerLoop;
   }

   public final void runout() {
      _state        = _runout;
      _runoutCycles = 0;
   }

   public final void gratuitousCycle() {
      _runoutCycles++;
      if (_runoutCycles == DoverEngine.RUNOUT_CYCLES) {
         _printMode = false;
         _state     = _idle;
      }
   }

   @Override
   public short statusWord(int word) {
      if (word == DoverEngine.SPECIAL_0_TO_15) {
         return Word16.fromInt((_countH ? DoverEngine.COUNT_H : 0) | DoverEngine.LS4 | DoverEngine.LASER_ON | DoverEngine.READY_TEMP);
      }
      if (word == DoverEngine.SPECIAL_16_TO_31) {
         return Word16.fromInt(DoverEngine.AC_MONITOR | DoverEngine.LS24_AND_LS31);
      }
      return (short) 0;
   }

   public final boolean holdsPage() {
      return _page != null;
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.writeInt("state", stateNumber());
      writer.writeInt("externalCommand1", _externalCommand1);
      writer.writeBool("printMode", _printMode);
      writer.writeInt("scanLine", _scanLine);
      writer.writeBool("sheetRequested", _sheetRequested);
      writer.writeBool("countH", _countH);
      writer.writeInt("runoutCycles", _runoutCycles);
      writer.writeBool("videoOn", _videoOn);
      writer.writeBool("cycleEnded", _cycleEnded);
      writer.writeBool("cycleFedSheet", _cycleFedSheet);
      savePageTo(writer);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _state            = stateNumbered(reader.readInt("state", stateNumber()));
      _externalCommand1 = reader.readInt("externalCommand1", _externalCommand1);
      _printMode        = reader.readBool("printMode", _printMode);
      _scanLine         = reader.readInt("scanLine", _scanLine);
      _sheetRequested   = reader.readBool("sheetRequested", _sheetRequested);
      _countH           = reader.readBool("countH", _countH);
      _runoutCycles     = reader.readInt("runoutCycles", _runoutCycles);
      _videoOn          = reader.readBool("videoOn", _videoOn);
      _cycleEnded       = reader.readBool("cycleEnded", _cycleEnded);
      _cycleFedSheet    = reader.readBool("cycleFedSheet", _cycleFedSheet);
      restorePageFrom(reader);
   }

}

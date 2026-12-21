package com.consultar.interim.display;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.timing.ScheduledEvents;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class DisplayController {

   private static final long        VERTICAL_BLANK_NANOSECONDS   = 665000;
   private static final long        SCANLINE_NANOSECONDS         = 38080;
   private static final long        WORD_NANOSECONDS             = 793;
   private static final int         BITS_PER_WORD                = 16;
   private static final int         LOW_RES_WORD_TIMES           = 2;
   private static final int         EVEN_FIELD_BLANK_SCANLINES   = 33;
   private static final int         ODD_FIELD_BLANK_SCANLINES    = 34;
   private static final int         FIELD_SCANLINE_STEP          = 2;
   private static final int         SCANLINE_STATES              = 32;
   private static final int         HORIZONTAL_BLANK_STATES      = 6;
   private static final long        HORIZONTAL_BLANK_NANOSECONDS = DisplayController.HORIZONTAL_BLANK_STATES * DisplayController.SCANLINE_NANOSECONDS
         / DisplayController.SCANLINE_STATES;
   private static final int         HSYNC_END_STATES             = 4;
   private static final long        HSYNC_END_NANOSECONDS        = DisplayController.HSYNC_END_STATES * DisplayController.SCANLINE_NANOSECONDS
         / DisplayController.SCANLINE_STATES;
   private static final int         VBLANK_START_STATES          = 1;
   private static final long        VBLANK_START_NANOSECONDS     = DisplayController.VBLANK_START_STATES * DisplayController.SCANLINE_NANOSECONDS
         / DisplayController.SCANLINE_STATES;
   private static final int         VBLANK_END_STATES            = 1;
   private static final long        VBLANK_END_NANOSECONDS       = DisplayController.VBLANK_END_STATES * DisplayController.SCANLINE_NANOSECONDS
         / DisplayController.SCANLINE_STATES;
   private static final int         EVENFIELD_STATES_TO_CLRBUF   = 15;
   private static final long        EVENFIELD_NANOSECONDS        = DisplayController.SCANLINE_NANOSECONDS
         - DisplayController.HORIZONTAL_BLANK_NANOSECONDS
         - DisplayController.EVENFIELD_STATES_TO_CLRBUF * DisplayController.SCANLINE_NANOSECONDS / DisplayController.SCANLINE_STATES;
   private static final Word16Field LOW_RES                      = new Word16Field(15, 1);
   private static final Word16Field WHITE_ON_BLACK               = new Word16Field(14, 1);
   private static final Word16Field XPREG                        = new Word16Field(0, 10);

   private final Scheduler               _scheduler;
   private final PriorityEncoder         _wakeups;
   private DisplayVerticalBlankScanline  _verticalBlankScanline;
   private DisplayScanlineEnd            _scanlineEnd;
   private DisplayVerticalBlankPulse     _verticalBlankPulse;
   private DisplayVerticalBlankEnd       _verticalBlankEnd;
   private DisplayEvenFieldFlip          _evenFieldFlip;
   private DisplayDWTWakeupClock         _dwtWakeupClock;
   private DisplayCURTWakeupClock        _curtWakeupClock;
   private DisplayIntermediateBufferLoad _intermediateBufferLoad;
   private DisplayHorizontalBlank        _horizontalBlank;
   private DisplayHorizontalSync         _horizontalSync;
   private DisplayWordTime               _wordTime;
   private DisplayFIFO                   _fifo;
   private short                         _intermediateBuffer;
   private boolean                       _intermediateBufferFull;
   private long                          _ddrCycle;
   private FrameBuffer                   _frameBuffer;
   private boolean                       _evenField;
   private boolean                       _verticalBlank;
   private int                           _blankScanlines;
   private int                           _scanline;
   private int                           _word;
   private boolean                       _dwtBlock;
   private boolean                       _dhtBlock;
   private boolean                       _curtWakeup;
   private boolean                       _curtBlock;
   private boolean                       _lowRes;
   private boolean                       _whiteOnBlack;
   private boolean                       _modeLoaded;
   private boolean                       _lowResLoaded;
   private boolean                       _whiteOnBlackLoaded;
   private int                           _cursorX;
   private short                         _cursor;
   private NoMRTWakeupObserver           _noMRTWakeupObserver;
   private MRTWakeupObserver             _mrtWakeupObserver;

   private void checkDWTWakeup() {
      _scheduler.reschedule(_dwtWakeupClock, 0);
   }

   private boolean wantsDWTWakeup() {
      return !_fifo.isFull() && !_dhtBlock && !_dwtBlock && !_verticalBlank;
   }

   private void clearBuffer() {
      _dwtBlock               = false;
      _intermediateBufferFull = false;
      _fifo.clear();
      checkDWTWakeup();
   }

   private boolean hadDDR() {
      return _ddrCycle == _scheduler.cycles() - 1;
   }

   private void unloadAtDCARC() {
      _scheduler.reschedule(_intermediateBufferLoad, 0);
   }

   private void startHorizontalSync(long skew) {
      _scheduler.schedule(_horizontalSync, DisplayController.HSYNC_END_NANOSECONDS - skew);
   }

   private void wakeCURT() {
      _curtWakeup = true;
      checkCURTWakeup();
   }

   private void checkCURTWakeup() {
      _scheduler.reschedule(_curtWakeupClock, 0);
   }

   private void startField(long skew) {
      _scheduler.schedule(_verticalBlankPulse, DisplayController.VBLANK_START_NANOSECONDS - skew);
      _scanline       = _evenField ? 0 : 1;
      _blankScanlines = 0;
      _scheduler.schedule(_verticalBlankScanline, DisplayController.SCANLINE_NANOSECONDS - skew);
   }

   private void endVerticalBlank(long skew) {
      _scheduler.schedule(_verticalBlankEnd, DisplayController.VBLANK_END_NANOSECONDS - skew);
      _scheduler.schedule(_horizontalBlank, DisplayController.HORIZONTAL_BLANK_NANOSECONDS - skew);
      _scheduler.schedule(_scanlineEnd, DisplayController.SCANLINE_NANOSECONDS - skew);
   }

   private void latchMode() {
      if (_modeLoaded) {
         _lowRes       = _lowResLoaded;
         _whiteOnBlack = _whiteOnBlackLoaded;
         _modeLoaded   = false;
      }
   }

   private int scanlineWords() {
      return _lowRes ? FrameBuffer.SCANLINE_WORDS / DisplayController.LOW_RES_WORD_TIMES : FrameBuffer.SCANLINE_WORDS;
   }

   private long wordNanoseconds() {
      return _lowRes ? DisplayController.LOW_RES_WORD_TIMES * DisplayController.WORD_NANOSECONDS : DisplayController.WORD_NANOSECONDS;
   }

   private void show(short data) {
      final short black = _whiteOnBlack ? Word16.complement(data) : data;
      if (_lowRes) {
         _frameBuffer.drawLowResWord(_scanline, _word, black);
      }
      else {
         _frameBuffer.drawWord(_scanline, _word, black);
      }
   }

   public DisplayController(Scheduler scheduler, PriorityEncoder wakeups) {
      _scheduler              = scheduler;
      _wakeups                = wakeups;
      _verticalBlankScanline  = new DisplayVerticalBlankScanline();
      _scanlineEnd            = new DisplayScanlineEnd();
      _verticalBlankPulse     = new DisplayVerticalBlankPulse();
      _verticalBlankEnd       = new DisplayVerticalBlankEnd();
      _evenFieldFlip          = new DisplayEvenFieldFlip();
      _dwtWakeupClock         = new DisplayDWTWakeupClock();
      _curtWakeupClock        = new DisplayCURTWakeupClock();
      _intermediateBufferLoad = new DisplayIntermediateBufferLoad();
      _horizontalBlank        = new DisplayHorizontalBlank();
      _horizontalSync         = new DisplayHorizontalSync();
      _wordTime               = new DisplayWordTime();
      _fifo                   = new DisplayFIFO();
      _intermediateBuffer     = (short) 0;
      _intermediateBufferFull = false;
      _ddrCycle               = -1;
      _frameBuffer            = new FrameBuffer();
      _evenField              = false;
      _verticalBlank          = true;
      _blankScanlines         = 0;
      _scanline               = 0;
      _word                   = 0;
      _dwtBlock               = true;
      _dhtBlock               = false;
      _curtWakeup             = false;
      _curtBlock              = false;
      _lowRes                 = false;
      _whiteOnBlack           = false;
      _modeLoaded             = false;
      _lowResLoaded           = false;
      _whiteOnBlackLoaded     = false;
      _cursorX                = 0;
      _cursor                 = (short) 0;
      _noMRTWakeupObserver    = new NoMRTWakeupObserver();
      _mrtWakeupObserver      = _noMRTWakeupObserver;
   }

   public final void reset() {
      _verticalBlankScanline.connect(this);
      _scanlineEnd.connect(this);
      _verticalBlankPulse.connect(this);
      _verticalBlankEnd.connect(this);
      _evenFieldFlip.connect(this);
      _dwtWakeupClock.connect(this);
      _curtWakeupClock.connect(this);
      _intermediateBufferLoad.connect(this);
      _horizontalBlank.connect(this);
      _horizontalSync.connect(this);
      _wordTime.connect(this);
      checkDWTWakeup();
      _scheduler.schedule(_verticalBlankScanline, DisplayController.VERTICAL_BLANK_NANOSECONDS);
   }

   public final void connectMRTWakeupObserver(MRTWakeupObserver observer) {
      _mrtWakeupObserver = observer;
   }

   public final void addEventsTo(ScheduledEvents events) {
      events.add(_verticalBlankScanline);
      events.add(_verticalBlankPulse);
      events.add(_verticalBlankEnd);
      events.add(_evenFieldFlip);
      events.add(_dwtWakeupClock);
      events.add(_curtWakeupClock);
      events.add(_horizontalSync);
      events.add(_horizontalBlank);
      events.add(_wordTime);
      events.add(_scanlineEnd);
      events.add(_intermediateBufferLoad);
   }

   public final FrameBuffer frameBuffer() {
      return _frameBuffer;
   }

   public final boolean evenfield() {
      return _evenField;
   }

   public final void loadDDR(short bus) {
      _fifo.load(bus);
      _ddrCycle = _scheduler.cycles();
      unloadAtDCARC();
      checkDWTWakeup();
   }

   public final void setmode(short bus) {
      _lowResLoaded       = DisplayController.LOW_RES.isSetIn(bus);
      _whiteOnBlackLoaded = DisplayController.WHITE_ON_BLACK.isSetIn(bus);
      _modeLoaded         = true;
   }

   public final void loadXPREG(short bus) {
      _cursorX = DisplayController.XPREG.extractFrom(Word16.complement(bus));
   }

   public final void loadCSR(short bus) {
      _cursor = bus;
   }

   public final void blockDWT() {
      _dwtBlock = true;
      checkDWTWakeup();
      if (!_dhtBlock) {
         _wakeups.assertWakeup(Task.DHT);
      }
   }

   public final void blockDHT() {
      _wakeups.removeWakeup(Task.DHT);
      _dhtBlock = true;
      checkDWTWakeup();
   }

   public final void blockCURT() {
      _curtBlock = true;
      checkCURTWakeup();
   }

   public final void removeWakeup(Task task) {
      _wakeups.removeWakeup(task);
   }

   public final void runCURT() {
      _curtWakeup = false;
      checkCURTWakeup();
   }

   public final void verticalBlankPulse() {
      _verticalBlank = true;
      checkDWTWakeup();
      _wakeups.assertWakeup(Task.DVT);
      _wakeups.assertWakeup(Task.DHT);
      _dhtBlock = false;
      if (_curtBlock) {
         _curtBlock = false;
         checkCURTWakeup();
      }
   }

   public final void verticalBlankEnd() {
      _verticalBlank = false;
      checkDWTWakeup();
   }

   public final void flipEvenField() {
      _evenField = !_evenField;
   }

   public final void clockDWTWakeup() {
      if (wantsDWTWakeup()) {
         _wakeups.assertWakeup(Task.DWT);
      }
      else {
         _wakeups.removeWakeup(Task.DWT);
      }
   }

   public final void clockCURTWakeup() {
      if (_curtWakeup && !_curtBlock) {
         _wakeups.assertWakeup(Task.CURT);
      }
      else {
         _wakeups.removeWakeup(Task.CURT);
      }
   }

   public final void loadIntermediateBuffer() {
      if (_intermediateBufferFull || _fifo.isEmpty()) {
         return;
      }
      if (hadDDR()) {
         _scheduler.reschedule(_intermediateBufferLoad, AltoTiming.CYCLE_NANOSECONDS);
         return;
      }
      _intermediateBuffer     = _fifo.take();
      _intermediateBufferFull = true;
      checkDWTWakeup();
   }

   public final void verticalBlankScanline(long skew) {
      _blankScanlines++;
      startHorizontalSync(skew);
      wakeCURT();
      clearBuffer();
      latchMode();
      if (_blankScanlines >= (_evenField ? DisplayController.EVEN_FIELD_BLANK_SCANLINES : DisplayController.ODD_FIELD_BLANK_SCANLINES)) {
         endVerticalBlank(skew);
      }
      else {
         _scheduler.schedule(_verticalBlankScanline, DisplayController.SCANLINE_NANOSECONDS - skew);
      }
   }

   public final void horizontalSyncEnd() {
      _wakeups.assertWakeup(Task.MRT);
      _mrtWakeupObserver.mrtWakeup();
   }

   public final void horizontalBlankEnd(long skew) {
      _word = 0;
      if (_scanline + DisplayController.FIELD_SCANLINE_STEP >= FrameBuffer.HEIGHT) {
         _scheduler.schedule(_evenFieldFlip, DisplayController.EVENFIELD_NANOSECONDS - skew);
      }
      _scheduler.schedule(_wordTime, wordNanoseconds() / DisplayController.BITS_PER_WORD - skew);
   }

   public final void wordTime(long skew) {
      if (_intermediateBufferFull) {
         show(_intermediateBuffer);
         _intermediateBufferFull = false;
         unloadAtDCARC();
      }
      else {
         show((short) 0);
      }
      _word++;
      if (_word < scanlineWords()) {
         _scheduler.schedule(_wordTime, wordNanoseconds() - skew);
      }
   }

   public final void scanlineEnd(long skew) {
      if (_cursorX < FrameBuffer.WIDTH) {
         _frameBuffer.drawCursor(_scanline, _cursorX, _cursor, _whiteOnBlack);
      }
      _scanline += DisplayController.FIELD_SCANLINE_STEP;
      startHorizontalSync(skew);
      wakeCURT();
      clearBuffer();
      if (_scanline >= FrameBuffer.HEIGHT) {
         startField(skew);
         return;
      }
      _scheduler.schedule(_horizontalBlank, DisplayController.HORIZONTAL_BLANK_NANOSECONDS - skew);
      _scheduler.schedule(_scanlineEnd, DisplayController.SCANLINE_NANOSECONDS - skew);
      latchMode();
   }

   public final void saveTo(SnapshotWriter writer) {
      _fifo.saveTo(writer);
      writer.writeWord(_intermediateBuffer);
      writer.writeBool(_intermediateBufferFull);
      writer.writeLong(_ddrCycle);
      _frameBuffer.saveTo(writer);
      writer.writeBool(_evenField);
      writer.writeBool(_verticalBlank);
      writer.writeInt(_blankScanlines);
      writer.writeInt(_scanline);
      writer.writeInt(_word);
      writer.writeBool(_dwtBlock);
      writer.writeBool(_dhtBlock);
      writer.writeBool(_curtWakeup);
      writer.writeBool(_curtBlock);
      writer.writeBool(_lowRes);
      writer.writeBool(_whiteOnBlack);
      writer.writeBool(_modeLoaded);
      writer.writeBool(_lowResLoaded);
      writer.writeBool(_whiteOnBlackLoaded);
      writer.writeInt(_cursorX);
      writer.writeWord(_cursor);
   }

   public final void restoreFrom(SnapshotReader reader) {
      _fifo.restoreFrom(reader);
      _intermediateBuffer     = reader.readWord();
      _intermediateBufferFull = reader.readBool();
      _ddrCycle               = reader.readLong();
      _frameBuffer.restoreFrom(reader);
      _evenField          = reader.readBool();
      _verticalBlank      = reader.readBool();
      _blankScanlines     = reader.readInt();
      _scanline           = reader.readInt();
      _word               = reader.readInt();
      _dwtBlock           = reader.readBool();
      _dhtBlock           = reader.readBool();
      _curtWakeup         = reader.readBool();
      _curtBlock          = reader.readBool();
      _lowRes             = reader.readBool();
      _whiteOnBlack       = reader.readBool();
      _modeLoaded         = reader.readBool();
      _lowResLoaded       = reader.readBool();
      _whiteOnBlackLoaded = reader.readBool();
      _cursorX            = reader.readInt();
      _cursor             = reader.readWord();
   }

   public void dispose() {
   }

}

package com.consultar.interim.display;

import com.consultar.interim.cpu.PriorityEncoder;
import com.consultar.interim.microcode.Task;
import com.consultar.interim.snapshot.SnapshotReader;
import com.consultar.interim.snapshot.SnapshotWriter;
import com.consultar.interim.timing.AltoTiming;
import com.consultar.interim.timing.Scheduler;
import com.consultar.interim.words.Word16;
import com.consultar.interim.words.Word16Field;

public class DisplayController {

   private static final long        VERTICAL_BLANK_NANOSECONDS   = 665000;
   private static final long        SCANLINE_NANOSECONDS         = AltoTiming.SCANLINE_NANOSECONDS;
   private static final long        WORD_NANOSECONDS             = 793;
   private static final int         LOW_RES_WORD_TIMES           = 2;
   private static final int         EVEN_FIELD_BLANK_SCANLINES   = 33;
   private static final int         ODD_FIELD_BLANK_SCANLINES    = 34;
   private static final int         EVEN_FIELD_FIRST_SCANLINE    = 0;
   private static final int         ODD_FIELD_FIRST_SCANLINE     = 1;
   private static final int         FIELD_SCANLINE_STEP          = 2;
   private static final int         SCANLINE_STATES              = 32;
   private static final long        STATE_NANOSECONDS            = DisplayController.SCANLINE_NANOSECONDS / DisplayController.SCANLINE_STATES;
   private static final int         HORIZONTAL_BLANK_STATES      = 6;
   private static final long        HORIZONTAL_BLANK_NANOSECONDS = DisplayController.HORIZONTAL_BLANK_STATES * DisplayController.STATE_NANOSECONDS;
   private static final int         HSYNC_END_STATES             = 4;
   private static final long        HSYNC_END_NANOSECONDS        = DisplayController.HSYNC_END_STATES * DisplayController.STATE_NANOSECONDS;
   private static final int         VBLANK_START_STATES          = 1;
   private static final long        VBLANK_START_NANOSECONDS     = DisplayController.VBLANK_START_STATES * DisplayController.STATE_NANOSECONDS;
   private static final int         VBLANK_END_STATES            = 1;
   private static final long        VBLANK_END_NANOSECONDS       = DisplayController.VBLANK_END_STATES * DisplayController.STATE_NANOSECONDS;
   private static final int         EVENFIELD_STATES_TO_CLRBUF   = 15;
   private static final long        EVENFIELD_NANOSECONDS        = DisplayController.SCANLINE_NANOSECONDS
         - DisplayController.HORIZONTAL_BLANK_NANOSECONDS - DisplayController.EVENFIELD_STATES_TO_CLRBUF * DisplayController.STATE_NANOSECONDS;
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

   private boolean preWake() {
      return !_fifo.stopwake() && !_dhtBlock && !_dwtBlock && !_verticalBlank;
   }

   private void clrbuf(long skew) {
      startHorizontalSync(skew);
      wakeCURT();
      clearBuffer();
      latchMode();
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
      _scanline       = _evenField ? DisplayController.EVEN_FIELD_FIRST_SCANLINE : DisplayController.ODD_FIELD_FIRST_SCANLINE;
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
      _scanline               = DisplayController.ODD_FIELD_FIRST_SCANLINE;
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

   public final void registerEvents() {
      _scheduler.add("display vertical blank scanline", _verticalBlankScanline);
      _scheduler.add("display VBLANKPULSE", _verticalBlankPulse);
      _scheduler.add("display VBLANK' rise", _verticalBlankEnd);
      _scheduler.add("display EVENFIELD", _evenFieldFlip);
      _scheduler.add("display DWT wakeup clock", _dwtWakeupClock);
      _scheduler.add("display CURT wakeup clock", _curtWakeupClock);
      _scheduler.add("display HSYNC fall", _horizontalSync);
      _scheduler.add("display HBLANK", _horizontalBlank);
      _scheduler.add("display word time", _wordTime);
      _scheduler.add("display CLRBUF", _scanlineEnd);
      _scheduler.add("display LOADIB", _intermediateBufferLoad);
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
      if (preWake()) {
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
         _scheduler.reschedule(_intermediateBufferLoad, AltoTiming.NOMINAL_CYCLE_NANOSECONDS);
         return;
      }
      _intermediateBuffer     = _fifo.take();
      _intermediateBufferFull = true;
      checkDWTWakeup();
   }

   public final void verticalBlankScanline(long skew) {
      _blankScanlines++;
      clrbuf(skew);
      if (_blankScanlines >= (_evenField ? DisplayController.EVEN_FIELD_BLANK_SCANLINES : DisplayController.ODD_FIELD_BLANK_SCANLINES)) {
         endVerticalBlank(skew);
      }
      else {
         _scheduler.schedule(_verticalBlankScanline, DisplayController.SCANLINE_NANOSECONDS - skew);
      }
   }

   public final void swakmrt() {
      _wakeups.assertWakeup(Task.MRT);
      _mrtWakeupObserver.mrtWakeup();
   }

   public final void horizontalBlankEnd(long skew) {
      _word = 0;
      if (_scanline + DisplayController.FIELD_SCANLINE_STEP >= FrameBuffer.HEIGHT) {
         _scheduler.schedule(_evenFieldFlip, DisplayController.EVENFIELD_NANOSECONDS - skew);
      }
      _scheduler.schedule(_wordTime, wordNanoseconds() / Word16.BITS - skew);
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
      clrbuf(skew);
      if (_scanline >= FrameBuffer.HEIGHT) {
         startField(skew);
         return;
      }
      _scheduler.schedule(_horizontalBlank, DisplayController.HORIZONTAL_BLANK_NANOSECONDS - skew);
      _scheduler.schedule(_scanlineEnd, DisplayController.SCANLINE_NANOSECONDS - skew);
   }

   public final void saveTo(SnapshotWriter writer) {
      writer.openSection("FIFO");
      _fifo.saveTo(writer);
      writer.closeSection();
      writer.writeWord("intermediateBuffer", _intermediateBuffer);
      writer.writeBool("intermediateBufferFull", _intermediateBufferFull);
      writer.writeLong("ddrCycle", _ddrCycle);
      writer.openSection("frame buffer");
      _frameBuffer.saveTo(writer);
      writer.closeSection();
      writer.writeBool("EVENFIELD", _evenField);
      writer.writeBool("VBLANK", _verticalBlank);
      writer.writeInt("blankScanlines", _blankScanlines);
      writer.writeInt("scanline", _scanline);
      writer.writeInt("word", _word);
      writer.writeBool("dwtBlock", _dwtBlock);
      writer.writeBool("dhtBlock", _dhtBlock);
      writer.writeBool("curtWakeup", _curtWakeup);
      writer.writeBool("curtBlock", _curtBlock);
      writer.writeBool("lowRes", _lowRes);
      writer.writeBool("whiteOnBlack", _whiteOnBlack);
      writer.writeBool("modeLoaded", _modeLoaded);
      writer.writeBool("lowResLoaded", _lowResLoaded);
      writer.writeBool("whiteOnBlackLoaded", _whiteOnBlackLoaded);
      writer.writeInt("cursorX", _cursorX);
      writer.writeWord("cursor", _cursor);
   }

   public final void restoreFrom(SnapshotReader reader) {
      reader.openSection("FIFO");
      _fifo.restoreFrom(reader);
      reader.closeSection();
      _intermediateBuffer     = reader.readWord("intermediateBuffer", _intermediateBuffer);
      _intermediateBufferFull = reader.readBool("intermediateBufferFull", _intermediateBufferFull);
      _ddrCycle               = reader.readLong("ddrCycle", _ddrCycle);
      reader.openSection("frame buffer");
      _frameBuffer.restoreFrom(reader);
      reader.closeSection();
      _evenField          = reader.readBool("EVENFIELD", _evenField);
      _verticalBlank      = reader.readBool("VBLANK", _verticalBlank);
      _blankScanlines     = reader.readInt("blankScanlines", _blankScanlines);
      _scanline           = reader.readInt("scanline", _scanline);
      _word               = reader.readInt("word", _word);
      _dwtBlock           = reader.readBool("dwtBlock", _dwtBlock);
      _dhtBlock           = reader.readBool("dhtBlock", _dhtBlock);
      _curtWakeup         = reader.readBool("curtWakeup", _curtWakeup);
      _curtBlock          = reader.readBool("curtBlock", _curtBlock);
      _lowRes             = reader.readBool("lowRes", _lowRes);
      _whiteOnBlack       = reader.readBool("whiteOnBlack", _whiteOnBlack);
      _modeLoaded         = reader.readBool("modeLoaded", _modeLoaded);
      _lowResLoaded       = reader.readBool("lowResLoaded", _lowResLoaded);
      _whiteOnBlackLoaded = reader.readBool("whiteOnBlackLoaded", _whiteOnBlackLoaded);
      _cursorX            = reader.readInt("cursorX", _cursorX);
      _cursor             = reader.readWord("cursor", _cursor);
   }

   public void dispose() {
   }

}

package com.consultar.altoalan.display;

import com.consultar.altoalan.cpu.PriorityEncoder;
import com.consultar.altoalan.cpu.Task;
import com.consultar.altoalan.timing.Scheduler;
import com.consultar.altoalan.words.Word16;
import com.consultar.altoalan.words.Word16Field;

public class DisplayController {

   private static final long        VERTICAL_BLANK_NANOSECONDS          = 665000;
   private static final long        VERTICAL_BLANK_SCANLINE_NANOSECONDS = 38080;
   private static final long        HORIZONTAL_BLANK_NANOSECONDS        = 6084;
   private static final long        WORD_NANOSECONDS                    = 842;
   private static final int         FIRST_WORD_TIMES                    = 3;
   private static final int         LOW_RES_WORD_TIMES                  = 2;
   private static final int         ODD_FIELD_BLANK_SCANLINES           = 35;
   private static final int         EVEN_FIELD_BLANK_SCANLINES          = 34;
   private static final int         FIELD_SCANLINE_STEP                 = 2;
   private static final Word16Field LOW_RES                             = new Word16Field(15, 1);
   private static final Word16Field WHITE_ON_BLACK                      = new Word16Field(14, 1);

   private final Scheduler              _scheduler;
   private final PriorityEncoder        _wakeups;
   private DisplayVerticalBlankScanline _verticalBlankScanline;
   private DisplayHorizontalBlank       _horizontalBlank;
   private DisplayWordTime              _wordTime;
   private DisplayFIFO                  _fifo;
   private FrameBuffer                  _frameBuffer;
   private boolean                      _evenField;
   private int                          _blankScanlines;
   private int                          _scanline;
   private int                          _word;
   private boolean                      _dwtBlock;
   private boolean                      _dhtBlock;
   private boolean                      _lowRes;
   private boolean                      _whiteOnBlack;
   private boolean                      _modeLoaded;
   private boolean                      _lowResLoaded;
   private boolean                      _whiteOnBlackLoaded;
   private boolean                      _xpregLoaded;
   private short                        _xpreg;
   private int                          _cursorX;
   private boolean                      _csrLoaded;
   private short                        _csr;
   private short                        _cursor;

   private void checkDWTWakeup() {
      if (!_fifo.isFull() && !_dhtBlock && !_dwtBlock) {
         _wakeups.assertWakeup(Task.DWT);
      }
      else {
         _wakeups.removeWakeup(Task.DWT);
      }
   }

   private void startField() {
      _evenField = !_evenField;
      _wakeups.assertWakeup(Task.DVT);
      _wakeups.removeWakeup(Task.DHT);
      _wakeups.removeWakeup(Task.DWT);
      _scanline       = _evenField ? 0 : 1;
      _blankScanlines = 0;
      _fifo.clear();
      _scheduler.schedule(_verticalBlankScanline, DisplayController.VERTICAL_BLANK_SCANLINE_NANOSECONDS);
   }

   private void endVerticalBlank(long skew) {
      _wakeups.assertWakeup(Task.DHT);
      _fifo.clear();
      _dwtBlock = false;
      _dhtBlock = false;
      checkDWTWakeup();
      _wakeups.assertWakeup(Task.CURT);
      _scheduler.schedule(_horizontalBlank, DisplayController.HORIZONTAL_BLANK_NANOSECONDS - skew);
   }

   private void endScanline(long skew) {
      if (_cursorX < FrameBuffer.WIDTH) {
         _frameBuffer.drawCursor(_scanline, _cursorX, _cursor, _whiteOnBlack);
      }
      _scanline += DisplayController.FIELD_SCANLINE_STEP;
      if (_scanline >= FrameBuffer.HEIGHT) {
         startField();
         return;
      }
      _wakeups.assertWakeup(Task.CURT);
      _wakeups.assertWakeup(Task.MRT);
      _scheduler.schedule(_horizontalBlank, DisplayController.HORIZONTAL_BLANK_NANOSECONDS - skew);
      _dwtBlock = false;
      checkDWTWakeup();
      _fifo.clear();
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
      _scheduler             = scheduler;
      _wakeups               = wakeups;
      _verticalBlankScanline = new DisplayVerticalBlankScanline();
      _horizontalBlank       = new DisplayHorizontalBlank();
      _wordTime              = new DisplayWordTime();
      _fifo                  = new DisplayFIFO();
      _frameBuffer           = new FrameBuffer();
      _evenField             = false;
      _blankScanlines        = 0;
      _scanline              = 0;
      _word                  = 0;
      _dwtBlock              = true;
      _dhtBlock              = false;
      _lowRes                = false;
      _whiteOnBlack          = false;
      _modeLoaded            = false;
      _lowResLoaded          = false;
      _whiteOnBlackLoaded    = false;
      _xpregLoaded           = false;
      _xpreg                 = (short) 0;
      _cursorX               = 0;
      _csrLoaded             = false;
      _csr                   = (short) 0;
      _cursor                = (short) 0;
   }

   public final void reset() {
      _verticalBlankScanline.connect(this);
      _horizontalBlank.connect(this);
      _wordTime.connect(this);
      checkDWTWakeup();
      _scheduler.schedule(_verticalBlankScanline, DisplayController.VERTICAL_BLANK_NANOSECONDS);
   }

   public final FrameBuffer frameBuffer() {
      return _frameBuffer;
   }

   public final boolean evenfield() {
      return _evenField;
   }

   public final void loadDDR(short bus) {
      _fifo.load(bus);
      checkDWTWakeup();
   }

   public final void setmode(short bus) {
      _lowResLoaded       = DisplayController.LOW_RES.isSetIn(bus);
      _whiteOnBlackLoaded = DisplayController.WHITE_ON_BLACK.isSetIn(bus);
      _modeLoaded         = true;
   }

   public final void loadXPREG(short bus) {
      if (!_xpregLoaded) {
         _xpregLoaded = true;
         _xpreg       = bus;
      }
   }

   public final void loadCSR(short bus) {
      if (!_csrLoaded) {
         _csrLoaded = true;
         _csr       = bus;
      }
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

   public final void removeWakeup(Task task) {
      _wakeups.removeWakeup(task);
   }

   public final void verticalBlankScanline(long skew) {
      _blankScanlines++;
      _wakeups.assertWakeup(Task.MRT);
      if (_blankScanlines >= (_evenField ? DisplayController.EVEN_FIELD_BLANK_SCANLINES : DisplayController.ODD_FIELD_BLANK_SCANLINES)) {
         endVerticalBlank(skew);
      }
      else {
         _scheduler.schedule(_verticalBlankScanline, DisplayController.VERTICAL_BLANK_SCANLINE_NANOSECONDS);
      }
   }

   public final void horizontalBlankEnd(long skew) {
      _word = 0;
      if (_csrLoaded) {
         _cursor    = _csr;
         _csrLoaded = false;
      }
      if (_xpregLoaded) {
         _cursorX     = Word16.complement(_xpreg) & 0xFFFF;
         _xpregLoaded = false;
      }
      _scheduler.schedule(_wordTime, _lowRes ? 0 : DisplayController.FIRST_WORD_TIMES * DisplayController.WORD_NANOSECONDS);
   }

   public final void wordTime(long skew) {
      if (_fifo.isEmpty()) {
         show((short) 0);
      }
      else {
         show(_fifo.take());
         checkDWTWakeup();
      }
      _word++;
      if (_word >= scanlineWords()) {
         endScanline(skew);
      }
      else {
         _scheduler.schedule(_wordTime, wordNanoseconds() - skew);
      }
   }

   public void dispose() {
   }

}

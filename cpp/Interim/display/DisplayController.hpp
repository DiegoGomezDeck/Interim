#ifndef DisplayController_hpp
#define DisplayController_hpp

#include "cpu/PriorityEncoder.hpp"
#include "cpu/Task.hpp"
#include "display/DisplayFIFO.hpp"
#include "display/DisplayHorizontalBlank.hpp"
#include "display/DisplayVerticalBlankScanline.hpp"
#include "display/DisplayVerticalSync.hpp"
#include "display/DisplayWordTime.hpp"
#include "display/FrameBuffer.hpp"
#include "display/MRTWakeupObserver.hpp"
#include "display/NoMRTWakeupObserver.hpp"
#include "timing/AltoTiming.hpp"
#include "timing/Scheduler.hpp"
#include "words/Word16Field.hpp"


class DisplayController {
private:
  static const long long VERTICAL_BLANK_NANOSECONDS         = 665000;
  static const long long SCANLINE_NANOSECONDS               = 38080;
  static const int       SCANLINE_HALVES                    = 2;
  static const long long HALF_SCANLINE_NANOSECONDS          = SCANLINE_NANOSECONDS / SCANLINE_HALVES;
  static const long long WORD_NANOSECONDS                   = 793;
  static const long long HORIZONTAL_BLANK_NANOSECONDS       = SCANLINE_NANOSECONDS - FrameBuffer::SCANLINE_WORDS * WORD_NANOSECONDS;
  static const int       LOW_RES_WORD_TIMES                 = 2;
  static const int       EVEN_FIELD_BLANK_SCANLINES         = 33;
  static const int       ODD_FIELD_BLANK_SCANLINES          = 34;
  static const int       VERTICAL_BLANK_LEAD_HALF_SCANLINES = 1;
  static const int       EVEN_FIELD_VSYNC_HALF_SCANLINES    = 4;
  static const int       ODD_FIELD_VSYNC_HALF_SCANLINES     = 5;
  static const int       FIELD_SCANLINE_STEP                = 2;
  static const int       FRAME_SCANLINES                    = FrameBuffer::HEIGHT + EVEN_FIELD_BLANK_SCANLINES + ODD_FIELD_BLANK_SCANLINES;
  static const long long FIELD_NANOSECONDS                  = FRAME_SCANLINES * HALF_SCANLINE_NANOSECONDS;

public:
  static const long long FIELD_CYCLES = FIELD_NANOSECONDS / AltoTiming::CYCLE_NANOSECONDS;

private:
  static const Word16Field LOW_RES;
  static const Word16Field WHITE_ON_BLACK;

  Scheduler* const             _scheduler;
  PriorityEncoder* const       _wakeups;
  DisplayVerticalBlankScanline _verticalBlankScanline;
  DisplayVerticalSync          _verticalSync;
  DisplayHorizontalBlank       _horizontalBlank;
  DisplayWordTime              _wordTime;
  DisplayFIFO                  _fifo;
  FrameBuffer                  _frameBuffer;
  bool                         _evenField;
  int                          _blankScanlines;
  int                          _scanline;
  int                          _word;
  bool                         _dwtBlock;
  bool                         _dhtBlock;
  bool                         _lowRes;
  bool                         _whiteOnBlack;
  bool                         _modeLoaded;
  bool                         _lowResLoaded;
  bool                         _whiteOnBlackLoaded;
  bool                         _xpregLoaded;
  unsigned short               _xpreg;
  int                          _cursorX;
  bool                         _csrLoaded;
  unsigned short               _csr;
  unsigned short               _cursor;
  NoMRTWakeupObserver          _noMRTWakeupObserver;
  MRTWakeupObserver*           _mrtWakeupObserver;

  void checkDWTWakeup();

  void wakeMRT();

  void startField(long long skew);

  long long verticalSyncNanoseconds() const;

  void endVerticalBlank(long long skew);

  void endScanline(long long skew);

  int scanlineWords() const;

  long long wordNanoseconds() const;

  void show(unsigned short data);

public:
  DisplayController(Scheduler* scheduler, PriorityEncoder* wakeups);

  void reset();

  void connectMRTWakeupObserver(MRTWakeupObserver* observer);

  const FrameBuffer& frameBuffer() const;

  bool evenfield() const;

  void loadDDR(unsigned short bus);

  void setmode(unsigned short bus);

  void loadXPREG(unsigned short bus);

  void loadCSR(unsigned short bus);

  void blockDWT();

  void blockDHT();

  void removeWakeup(Task task);

  void verticalBlankScanline(long long skew);

  void verticalSync();

  void horizontalBlankEnd();

  void wordTime(long long skew);

};


#endif

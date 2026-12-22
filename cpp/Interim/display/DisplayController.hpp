#ifndef DisplayController_hpp
#define DisplayController_hpp

#include "cpu/PriorityEncoder.hpp"
#include "display/DisplayCURTWakeupClock.hpp"
#include "display/DisplayDWTWakeupClock.hpp"
#include "display/DisplayEvenFieldFlip.hpp"
#include "display/DisplayFIFO.hpp"
#include "display/DisplayHorizontalBlank.hpp"
#include "display/DisplayHorizontalSync.hpp"
#include "display/DisplayIntermediateBufferLoad.hpp"
#include "display/DisplayScanlineEnd.hpp"
#include "display/DisplayVerticalBlankEnd.hpp"
#include "display/DisplayVerticalBlankPulse.hpp"
#include "display/DisplayVerticalBlankScanline.hpp"
#include "display/DisplayWordTime.hpp"
#include "display/FrameBuffer.hpp"
#include "display/MRTWakeupObserver.hpp"
#include "display/NoMRTWakeupObserver.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/ScheduledEvents.hpp"
#include "timing/Scheduler.hpp"
#include "words/Word16Field.hpp"


class DisplayController {
private:
  static const long long VERTICAL_BLANK_NANOSECONDS   = 665000;
  static const long long SCANLINE_NANOSECONDS         = 38080;
  static const long long WORD_NANOSECONDS             = 793;
  static const int       BITS_PER_WORD                = 16;
  static const int       LOW_RES_WORD_TIMES           = 2;
  static const int       EVEN_FIELD_BLANK_SCANLINES   = 33;
  static const int       ODD_FIELD_BLANK_SCANLINES    = 34;
  static const int       EVEN_FIELD_FIRST_SCANLINE    = 0;
  static const int       ODD_FIELD_FIRST_SCANLINE     = 1;
  static const int       FIELD_SCANLINE_STEP          = 2;
  static const int       SCANLINE_STATES              = 32;
  static const int       HORIZONTAL_BLANK_STATES      = 6;
  static const long long HORIZONTAL_BLANK_NANOSECONDS = HORIZONTAL_BLANK_STATES * SCANLINE_NANOSECONDS / SCANLINE_STATES;
  static const int       HSYNC_END_STATES             = 4;
  static const long long HSYNC_END_NANOSECONDS        = HSYNC_END_STATES * SCANLINE_NANOSECONDS / SCANLINE_STATES;
  static const int       VBLANK_START_STATES          = 1;
  static const long long VBLANK_START_NANOSECONDS     = VBLANK_START_STATES * SCANLINE_NANOSECONDS / SCANLINE_STATES;
  static const int       VBLANK_END_STATES            = 1;
  static const long long VBLANK_END_NANOSECONDS       = VBLANK_END_STATES * SCANLINE_NANOSECONDS / SCANLINE_STATES;
  static const int       EVENFIELD_STATES_TO_CLRBUF   = 15;
  static const long long EVENFIELD_NANOSECONDS        = SCANLINE_NANOSECONDS - HORIZONTAL_BLANK_NANOSECONDS - EVENFIELD_STATES_TO_CLRBUF * SCANLINE_NANOSECONDS / SCANLINE_STATES;

  static const Word16Field LOW_RES;
  static const Word16Field WHITE_ON_BLACK;
  static const Word16Field XPREG;

  Scheduler* const              _scheduler;
  PriorityEncoder* const        _wakeups;
  DisplayVerticalBlankScanline  _verticalBlankScanline;
  DisplayScanlineEnd            _scanlineEnd;
  DisplayVerticalBlankPulse     _verticalBlankPulse;
  DisplayVerticalBlankEnd       _verticalBlankEnd;
  DisplayEvenFieldFlip          _evenFieldFlip;
  DisplayDWTWakeupClock         _dwtWakeupClock;
  DisplayCURTWakeupClock        _curtWakeupClock;
  DisplayIntermediateBufferLoad _intermediateBufferLoad;
  DisplayHorizontalBlank        _horizontalBlank;
  DisplayHorizontalSync         _horizontalSync;
  DisplayWordTime               _wordTime;
  DisplayFIFO                   _fifo;
  unsigned short                _intermediateBuffer;
  bool                          _intermediateBufferFull;
  long long                     _ddrCycle;
  FrameBuffer                   _frameBuffer;
  bool                          _evenField;
  bool                          _verticalBlank;
  int                           _blankScanlines;
  int                           _scanline;
  int                           _word;
  bool                          _dwtBlock;
  bool                          _dhtBlock;
  bool                          _curtWakeup;
  bool                          _curtBlock;
  bool                          _lowRes;
  bool                          _whiteOnBlack;
  bool                          _modeLoaded;
  bool                          _lowResLoaded;
  bool                          _whiteOnBlackLoaded;
  int                           _cursorX;
  unsigned short                _cursor;
  NoMRTWakeupObserver           _noMRTWakeupObserver;
  MRTWakeupObserver*            _mrtWakeupObserver;

  void checkDWTWakeup();

  bool wantsDWTWakeup() const;

  void clearBuffer();

  bool hadDDR() const;

  void unloadAtDCARC();

  void startHorizontalSync(long long skew);

  void wakeCURT();

  void checkCURTWakeup();

  void startField(long long skew);

  void endVerticalBlank(long long skew);

  void latchMode();

  int scanlineWords() const;

  long long wordNanoseconds() const;

  void show(unsigned short data);

public:
  DisplayController(Scheduler* scheduler, PriorityEncoder* wakeups);

  void reset();

  void connectMRTWakeupObserver(MRTWakeupObserver* observer);

  void addEventsTo(ScheduledEvents* events);

  const FrameBuffer& frameBuffer() const;

  bool evenfield() const;

  void loadDDR(unsigned short bus);

  void setmode(unsigned short bus);

  void loadXPREG(unsigned short bus);

  void loadCSR(unsigned short bus);

  void blockDWT();

  void blockDHT();

  void blockCURT();

  void removeWakeup(Task task);

  void runCURT();

  void verticalBlankPulse();

  void verticalBlankEnd();

  void flipEvenField();

  void clockDWTWakeup();

  void clockCURTWakeup();

  void loadIntermediateBuffer();

  void verticalBlankScanline(long long skew);

  void horizontalSyncEnd();

  void horizontalBlankEnd(long long skew);

  void wordTime(long long skew);

  void scanlineEnd(long long skew);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif

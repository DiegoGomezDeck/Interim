#ifndef DisplayController_hpp
#define DisplayController_hpp

#include "cpu/PriorityEncoder.hpp"
#include "cpu/Task.hpp"
#include "display/DisplayFIFO.hpp"
#include "display/DisplayHorizontalBlank.hpp"
#include "display/DisplayVerticalBlankScanline.hpp"
#include "display/DisplayWordTime.hpp"
#include "display/FrameBuffer.hpp"
#include "timing/Scheduler.hpp"
#include "words/Word16Field.hpp"


class DisplayController {
private:
  static const long long VERTICAL_BLANK_NANOSECONDS          = 665000;
  static const long long VERTICAL_BLANK_SCANLINE_NANOSECONDS = 38080;
  static const long long HORIZONTAL_BLANK_NANOSECONDS        = 6084;
  static const long long WORD_NANOSECONDS                    = 842;
  static const int       FIRST_WORD_TIMES                    = 3;
  static const int       LOW_RES_WORD_TIMES                  = 2;
  static const int       ODD_FIELD_BLANK_SCANLINES           = 35;
  static const int       EVEN_FIELD_BLANK_SCANLINES          = 34;
  static const int       FIELD_SCANLINE_STEP                 = 2;

  static const Word16Field LOW_RES;
  static const Word16Field WHITE_ON_BLACK;

  Scheduler* const             _scheduler;
  PriorityEncoder* const       _wakeups;
  DisplayVerticalBlankScanline _verticalBlankScanline;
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

  void checkDWTWakeup();

  void startField();

  void endVerticalBlank(long long skew);

  void endScanline(long long skew);

  int scanlineWords() const;

  long long wordNanoseconds() const;

  void show(unsigned short data);

public:
  DisplayController(Scheduler* scheduler, PriorityEncoder* wakeups);

  void reset();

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

  void horizontalBlankEnd(long long skew);

  void wordTime(long long skew);

};


#endif

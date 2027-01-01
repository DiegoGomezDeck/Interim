#ifndef DoverEngine_hpp
#define DoverEngine_hpp

#include "dover/DoverColdStart.hpp"
#include "dover/DoverEngineState.hpp"
#include "dover/DoverIdle.hpp"
#include "dover/DoverInnerLoop.hpp"
#include "dover/DoverRunout.hpp"
#include "dover/NoPageSink.hpp"
#include "dover/PageSink.hpp"
#include "dover/PrintedPage.hpp"
#include "dover/PrintingEngine.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class DoverEngine : public PrintingEngine {
private:
  static const int LS4              = 0200;
  static const int LASER_ON         = 020;
  static const int READY_TEMP       = 04;
  static const int AC_MONITOR       = 02000;
  static const int LS24_AND_LS31    = 04;
  static const int SPECIAL_0_TO_15  = 8;
  static const int SPECIAL_16_TO_31 = 9;
  static const int PRINT_REQUEST    = 1;
  static const int BEFORE_CS5       = 375;
  static const int CYCLE_SCAN_LINES = PrintedPage::SCANLINES;
  static const int COUNT_H_LINE     = 3136;
  static const int COUNT_H          = 010000;
  static const int RUNOUT_CYCLES    = 8;
  static const int CLOCK_BASE       = 4096;
  static const int BITS_PER_CLOCK   = 4;
  static const int TENTHS           = 10;
  static const int SCAN_TENTHS      = 117;
  static const int STATES           = 4;

  DoverIdle         _idle;
  DoverColdStart    _coldStart;
  DoverInnerLoop    _innerLoop;
  DoverRunout       _runout;
  NoPageSink        _noPageSink;
  PageSink*         _pageSink;
  PrintedPage*      _page;
  DoverEngineState* _states[STATES];
  DoverEngineState* _state;
  int               _externalCommand1;
  bool              _printMode;
  int               _scanLine;
  bool              _sheetRequested;
  bool              _countH;
  int               _runoutCycles;
  bool              _videoOn;
  bool              _cycleEnded;
  bool              _cycleFedSheet;

  void endSheet();

  int bitsPerInch(int bitClock) const;

  void holdPage();

  int stateNumber() const;

  DoverEngineState* stateNumbered(int number) const;

  void savePageTo(SnapshotWriter* writer) const;

  void restorePageFrom(SnapshotReader* reader);

public:
  DoverEngine();

  ~DoverEngine();

  void connect(PageSink* pageSink);

  void externalCommand1(int value);

  bool printMode() const;

  bool scanLine();

  bool feedsSheet() const;

  void videoOn(int bitClock);

  void video(int scanLine, int word, unsigned short data);

  void videoOff();

  void coldStart();

  void requestSheet();

  bool sheetRequested() const;

  void innerLoop();

  void runout();

  void gratuitousCycle();

  unsigned short statusWord(int word) const;

  bool holdsPage() const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif

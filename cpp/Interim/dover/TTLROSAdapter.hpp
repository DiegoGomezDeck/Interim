#ifndef TTLROSAdapter_hpp
#define TTLROSAdapter_hpp

#include "dover/NoEIP.hpp"
#include "dover/NoSheetObserver.hpp"
#include "dover/PrintingEngine.hpp"
#include "dover/ROSLineSync.hpp"
#include "dover/ScanLineTiming.hpp"
#include "dover/SheetObserver.hpp"
#include "orbit/BandBuffer.hpp"
#include "orbit/EIPInterface.hpp"
#include "orbit/ROSStatusWords.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/Scheduler.hpp"
#include "words/Word16Field.hpp"


class TTLROSAdapter : public ROSStatusWords {
private:
  static const int BUFFER_RESET       = 0;
  static const int SET_SCALES         = 1;
  static const int SET_BIT_CLOCK      = 2;
  static const int SET_MOTOR_SPEED    = 3;
  static const int SET_LINE_SYNC      = 4;
  static const int SET_PAGE_SYNC      = 5;
  static const int EXTERNAL_COMMAND_1 = 6;
  static const int SET_VIDEO_GATE     = 7;
  static const int ROS_WORD           = 0;
  static const int COMMAND_WORD       = 1;
  static const int BIT_CLOCK_WORD     = 2;
  static const int MOTOR_SPEED_WORD   = 3;
  static const int LINE_SYNC_WORD     = 4;
  static const int PAGE_SYNC_WORD     = 5;
  static const int EXTERNAL_WORD      = 6;
  static const int VIDEO_GATE_WORD    = 7;
  static const int SCALE_STATUS_SHIFT = 12;
  static const int EXTEND_VIDEO       = 040;
  static const int TEST_PAGE_SYNC     = 010;
  static const int COMMAND_LOCAL      = 04;
  static const int COMMAND_BEAM_ON    = 02;
  static const int TEST_MODE          = 01;
  static const int STATUS_BIT_1       = 040000;
  static const int PRINT_MODE         = STATUS_BIT_1;
  static const int STATUS_BIT_2       = 020000;
  static const int STATUS_BIT_3       = 010000;
  static const int BUFFER_UNDERFLOW   = STATUS_BIT_2;
  static const int PACKETS_OK         = STATUS_BIT_3;
  static const int FIRST_ENGINE_WORD  = 8;
  static const int SEND_VIDEO         = 0100000;
  static const int DELAY_BASE         = 4096;
  static const int DOVER_I_LINES      = 4;
  static const int NO_PAGE_SYNC       = -1;
  static const int NO_VIDEO           = -1;
  static const int LINE_COUNT         = 017;
  static const int LINE_COUNT_SHIFT   = 12;
  static const int SCANLINE_WORDS     = BandBuffer::SCANLINE_WORDS;

  static const Word16Field CODE;
  static const Word16Field ARGUMENT;
  static const Word16Field BIT_SCALE;
  static const Word16Field MOTOR_SCALE;

  PrintingEngine* const       _engine;
  Scheduler* const            _scheduler;
  const ScanLineTiming* const _timing;
  ROSLineSync                 _lineSync;
  NoEIP                       _noEIP;
  EIPInterface*               _eip;
  NoSheetObserver             _noSheetObserver;
  SheetObserver*              _sheetObserver;
  unsigned short              _lastCommand;
  bool                        _bufferUnderflow;
  bool                        _packetsOK;
  int                         _scales;
  int                         _bitClock;
  int                         _motorSpeed;
  int                         _lineSyncDelay;
  int                         _pageSyncDelay;
  int                         _videoGate;
  int                         _scanLine;
  int                         _videoLine;
  unsigned short              _lastData;

  void connectEvents();

  int scaleBit(int scale, int statusBit) const;

  void externalCommand1(int argument);

  void scheduleLineSync();

  bool sendVideo() const;

  int lineCount() const;

  int videoStart() const;

  int videoGateLines() const;

  void startEngineCycle();

  void countVideoLine();

  void video();

  unsigned short videoData();

public:
  TTLROSAdapter(PrintingEngine* engine, Scheduler* scheduler, const ScanLineTiming* timing);

  void reset();

  void connect(EIPInterface* eip);

  void connect(SheetObserver* sheetObserver);

  bool isPrinting() const;

  void command(unsigned short word);

  unsigned short statusWord(int word) const;

  void lineSync();

  void registerEvents();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif

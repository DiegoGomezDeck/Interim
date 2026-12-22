#ifndef OrbitController_hpp
#define OrbitController_hpp

#include "cpu/PriorityEncoder.hpp"
#include "cpu/SIOBoard.hpp"
#include "orbit/BandBuffer.hpp"
#include "orbit/EIPInterface.hpp"
#include "orbit/OrbitEIP.hpp"
#include "orbit/OrbitRefreshTimer.hpp"
#include "orbit/ROSInterface.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/Scheduler.hpp"
#include "words/Word16Field.hpp"


class OrbitController : public SIOBoard {
private:
  static const int       BEHIND              = 020;
  static const int       STABLE_ROS          = 040;
  static const int       INCON               = 0100;
  static const int       RESET               = 1;
  static const int       CLRFRESH            = 2;
  static const int       WHICH               = 4;
  static const int       SET_GOAWAY          = 010;
  static const int       CLR_BEHIND          = 020;
  static const int       SLOTTAKE            = 0100;
  static const int       ESS                 = 0200;
  static const int       AUX_SHIFT           = 8;
  static const int       STATUS_ADDRESSES    = 077;
  static const int       PRINTERS            = 4;
  static const int       SOFTWARE_BOOT       = 0100000;
  static const int       DBC_SHIFT           = 12;
  static const long long REFRESH_NANOSECONDS = 2000000;

  static const Word16Field X;
  static const Word16Field Y;
  static const Word16Field MINUS_HEIGHT;
  static const Word16Field DBC;
  static const Word16Field WIDTH;

  Scheduler* const       _scheduler;
  PriorityEncoder* const _wakeups;
  ROSInterface*          _ros;
  OrbitRefreshTimer      _refreshTimer;
  OrbitEIP               _eip;
  bool                   _run;
  bool                   _refresh;
  bool                   _iacs;
  bool                   _goAway;
  bool                   _slotTake;
  int                    _statusAddress;
  int                    _fa;
  BandBuffer             _bufferA;
  BandBuffer             _bufferB;
  BandBuffer*            _image;
  BandBuffer*            _output;
  bool                   _incon;
  bool                   _behind;
  int                    _outputX;
  int                    _outputWord;
  unsigned short         _rob;
  unsigned short         _ink[BandBuffer::SCANLINES];
  int                    _x;
  int                    _y;
  int                    _height;
  int                    _dbc;
  int                    _width;
  int                    _characterX;
  int                    _characterY;
  int                    _bitsMerged;

  void connectEvents();

  void resetOrbit();

  void nextScanLine();

  void switchBuffers();

  void merge(bool sourceBit);

  bool inkBit(int x, int y) const;

  int fontBit() const;

  void updateWakeup();

  void restoreBuffers(bool imageIsB);

public:
  OrbitController(Scheduler* scheduler, PriorityEncoder* wakeups, ROSInterface* ros);

  void reset();

  void refreshTimer(long long skew);

  bool refresh() const;

  void startf(unsigned short bus);

  void block();

  void boot();

  void control(unsigned short word);

  unsigned short status() const;

  void xy(unsigned short word);

  void height(unsigned short word);

  void dbcWidthSet(unsigned short word);

  void fontData(unsigned short word);

  void ink(unsigned short word);

  unsigned short deltaWC() const;

  unsigned short dbcWidthRead() const;

  bool iacs() const;

  EIPInterface* eip();

  bool slotTake() const;

  int fa() const;

  unsigned short outputData();

  void rosCommand(unsigned short word);

  void connectROS(ROSInterface* ros);

  void registerEvents();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif

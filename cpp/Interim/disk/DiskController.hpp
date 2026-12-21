#ifndef DiskController_hpp
#define DiskController_hpp

#include "cpu/PriorityEncoder.hpp"
#include "disk/DiabloDrive.hpp"
#include "disk/DiskCarry.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskReadyOneShot.hpp"
#include "disk/DiskSeclate.hpp"
#include "disk/DiskSectorPulse.hpp"
#include "disk/DiskSTSKENA.hpp"
#include "disk/DiskWAKEKWDT.hpp"
#include "disk/DiskSeekEnd.hpp"
#include "disk/DiskStrobon.hpp"
#include "disk/DiskUnit.hpp"
#include "disk/DiskWordTime.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/AltoTiming.hpp"
#include "timing/ScheduledEvents.hpp"
#include "timing/Scheduler.hpp"
#include "words/Word16Field.hpp"

#include <string>


class DiskController {
private:
  static const int            WORD_BITS           = 16;
  static const long long      STSKENA_NANOSECONDS = 2 * AltoTiming::CYCLE_NANOSECONDS;
  static const long long      WAKEKWD_NANOSECONDS = AltoTiming::CYCLE_NANOSECONDS;
  static const long long      WDALLOW_NANOSECONDS = 2 * AltoTiming::CYCLE_NANOSECONDS;
  static const long long      SECLATE_NANOSECONDS = 86000;
  static const long long      READY_NANOSECONDS   = 2070000;
  static const long long      ADDRACK_NANOSECONDS = 35000;
  static const long long      TIMEOUT_NANOSECONDS = 69000;
  static const int            SECTOR_SHIFT        = 12;
  static const unsigned short SECTOR_BITS         = 0170000;
  static const unsigned short S_4_TO_7            = 07400;
  static const unsigned short SEEKFAIL            = 0200;
  static const unsigned short SEEK                = 0100;
  static const unsigned short NOTRDY              = 040;
  static const unsigned short DATALATE            = 020;
  static const unsigned short CHSM                = 04;
  static const unsigned short S_12_14_15          = 013;
  static const unsigned short FATAL_ERRORS        = SEEKFAIL | NOTRDY | DATALATE;
  static const unsigned short ERROR_LATCHES       = SEEKFAIL | NOTRDY | DATALATE | CHSM;
  static const unsigned short SYNC_WORD           = 1;
  static const unsigned short BUS_8_TO_13         = 0374;
  static const unsigned short A36_A37             = 0377;
  static const unsigned short RECNO_0             = 01;
  static const unsigned short RECNO_1             = 02;
  static const int            READ_ACTION         = 0;
  static const int            CHECK_ACTION        = 1;
  static const int            RWC_READ            = 0;
  static const int            RWC_CHECK           = 2;
  static const int            RWC_WRITE           = 3;
  static const int            RECORD_SHIFT        = 2;
  static const int            RECORDS             = 3;
  static const int            NEXT_08             = 2;
  static const int            NEXT_09             = 1;

  static const Word16Field A_14;
  static const Word16Field A_15;
  static const Word16Field C_8_TO_9;
  static const Word16Field C_14;
  static const Word16Field XFEROFF;
  static const Word16Field WDINHIB;
  static const Word16Field WFFO;
  static const Word16Field SENDADR;

  Scheduler* const       _scheduler;
  PriorityEncoder* const _wakeups;
  DiskSectorPulse        _sectorPulse;
  DiskWordTime           _wordTime;
  DiskCarry              _carry;
  DiskSeclate            _seclateTime;
  DiskReadyOneShot       _readyOneShotEnd;
  DiskSeekEnd            _drive0SeekEnd;
  DiskSeekEnd            _drive1SeekEnd;
  DiskStrobon            _strobonTime;
  DiskSTSKENA            _stskenaTime;
  DiskWAKEKWDT           _wakekwdtTime;
  DiabloDrive            _drive0;
  DiabloDrive            _drive1;
  DiabloDrive*           _selectedDrive;
  int                    _sector;
  int                    _sectorWordTime;
  int                    _wordTimesLeft;
  unsigned short         _kstat;
  bool                   _seclate;
  bool                   _readyOneShot;
  bool                   _xferoff;
  bool                   _wdinhib;
  bool                   _wffo;
  bool                   _sendadr;
  bool                   _bitCounterEnabled;
  bool                   _wdinit;
  bool                   _wddone;
  bool                   _kdataLoaded;
  bool                   _syncWordWritten;
  unsigned short         _inputData;
  unsigned short         _kdata;
  unsigned short         _kadr;
  int                    _record;
  bool                   _dataTransfer;
  bool                   _strobon;
  bool                   _restore;
  std::string            _fault;

  void setKSTAT(unsigned short bits);

  void clearKSTAT(unsigned short bits);

  void sampleREADY();

  void latchNOTRDY();

  void triggerReadyOneShot();

  void errwake();

  void setSTSKENA();

  void nextSector();

  void startWordTimes(long long sinceSectorPulse, long long skew);

  void spinDisk();

  bool rwGates() const;

  void transferWord();

  void writeWord();

  void startRecordWrite();

  int outgoingWordTime() const;

  bool stskena() const;

  bool wdtskena() const;

  bool isWrite() const;

  bool isBitCounting() const;

  void seek(int cylinder);

  void holdStrobon(long long nanoseconds);

  DiabloDrive* drive(DiskUnit unit);

  DiskSeekEnd* seekEndOf(const DiabloDrive* seekingDrive);

  bool isReady() const;

  long long wordNanoseconds() const;

  long long carryNanoseconds() const;

public:
  DiskController(Scheduler* scheduler, PriorityEncoder* wakeups);

  void loadPack(DiskUnit unit, DiskPack* pack);

  void addEventsTo(ScheduledEvents* events);

  void reset();

  unsigned short kstat() const;

  unsigned short kdata() const;

  void loadKDATA(unsigned short bus);

  void loadKADR(unsigned short bus);

  void loadKCOMM(unsigned short bus);

  void clrstat();

  void loadKSTAT(unsigned short bus);

  bool wdinit() const;

  void blockKSEC();

  void stopKSYSCLK();

  void blockKWD();

  bool xfrdat() const;

  int rwc() const;

  int recno() const;

  void increcno();

  bool swrnrdy() const;

  bool nfer() const;

  void strobe();

  bool hasFault() const;

  const std::string& fault() const;

  bool strobon() const;

  void endStrobe();

  void sectorPulse(long long skew);

  void wordTime(long long skew);

  void carry();

  void seclate(long long skew);

  void endReadyOneShot();

  void endSeek(DiskUnit unit);

  void clockSTSKENA();

  void clockWAKEKWDT();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif

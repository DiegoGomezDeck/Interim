#ifndef TridentController_hpp
#define TridentController_hpp

#include "cpu/PriorityEncoder.hpp"
#include "cpu/SIOBoard.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentDrive.hpp"
#include "trident/TridentPack.hpp"
#include "trident/TridentSectorPulse.hpp"


class TridentController : public SIOBoard {
private:
  static const int            DRIVES                 = 8;
  static const int            SECTORS                = 9;
  static const long long      REVOLUTION_NANOSECONDS = 16666667;
  static const long long      SECTOR_NANOSECONDS     = REVOLUTION_NANOSECONDS / SECTORS;
  static const unsigned short SOFTWARE_BOOT          = 0100000;
  static const unsigned short RUN_ENABLE_OFF         = 020;
  static const unsigned short RUN_ENABLE_ON          = 040;
  static const unsigned short HEAD_OVERFLOW          = 0040000;
  static const unsigned short DEVICE_CHECK           = 0020000;
  static const unsigned short NOT_SELECTED           = 0010000;
  static const unsigned short NOT_ON_LINE            = 0004000;
  static const unsigned short NOT_READY              = 0002000;
  static const unsigned short SECTOR_COUNT           = 017;

  Scheduler* const       _scheduler;
  PriorityEncoder* const _wakeups;
  TridentSectorPulse     _sectorPulse;
  TridentDrive*          _drives[DRIVES];
  int                    _selectedDrive;
  int                    _sector;
  bool                   _runEnable;

  bool selectsADrive() const;

  bool isNotOnline() const;

  bool isNotReady() const;

  int flag(bool condition, unsigned short bit) const;

  void stop();

public:
  TridentController(Scheduler* scheduler, PriorityEncoder* wakeups);

  ~TridentController();

  void reset();

  void loadPack(int drive, TridentPack* pack);

  TridentDrive* drive(int drive);

  void selectDrive(int drive);

  bool isRunEnabled() const;

  void startf(unsigned short bus);

  void sectorPulse(long long skew);

  unsigned short status() const;

  void blockOutput();

  void blockInput();

};


#endif

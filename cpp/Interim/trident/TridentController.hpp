#ifndef TridentController_hpp
#define TridentController_hpp

#include "cpu/PriorityEncoder.hpp"
#include "cpu/SIOBoard.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentDrive.hpp"
#include "trident/TridentOutputFIFO.hpp"
#include "trident/TridentOutputWordTime.hpp"
#include "trident/TridentPack.hpp"
#include "trident/TridentSectorPulse.hpp"


class TridentController : public SIOBoard {
private:
  static const int            DRIVES                   = 8;
  static const int            SECTORS                  = 9;
  static const long long      REVOLUTION_NANOSECONDS   = 16666667;
  static const long long      SECTOR_NANOSECONDS       = REVOLUTION_NANOSECONDS / SECTORS;
  static const unsigned short SOFTWARE_BOOT            = 0100000;
  static const unsigned short RUN_ENABLE_OFF           = 020;
  static const unsigned short RUN_ENABLE_ON            = 040;
  static const unsigned short HEAD_OVERFLOW            = 0040000;
  static const unsigned short DEVICE_CHECK             = 0020000;
  static const unsigned short NOT_SELECTED             = 0010000;
  static const unsigned short NOT_ON_LINE              = 0004000;
  static const unsigned short NOT_READY                = 0002000;
  static const unsigned short SECTOR_COUNT             = 017;
  static const long long      COMMAND_WORD_NANOSECONDS = SECTOR_NANOSECONDS / 2240;
  static const int            OUTPUT_WAKEUP_WORDS      = 12;
  static const unsigned short WAIT_FOR_SECTOR          = 0100000;
  static const unsigned short TAG_ENABLE               = 010000;
  static const unsigned short TAG_COMMAND              = 060000;
  static const unsigned short CONTROL                  = 0;
  static const unsigned short SET_HEAD                 = 020000;
  static const unsigned short SET_CYLINDER             = 040000;
  static const unsigned short SET_DRIVE                = 060000;
  static const unsigned short HEAD_ADDRESS             = 037;
  static const unsigned short CYLINDER_ADDRESS         = 01777;
  static const unsigned short DRIVE_ADDRESS            = 017;
  static const unsigned short HEAD_ADVANCE             = 01;
  static const unsigned short REZERO                   = 02;
  static const unsigned short HEAD_SELECT              = 04;
  static const unsigned short DEVICE_CHECK_RESET       = 010;
  static const unsigned short RESET_HEAD_REGISTER      = 020;

  Scheduler* const       _scheduler;
  PriorityEncoder* const _wakeups;
  TridentSectorPulse     _sectorPulse;
  TridentDrive*          _drives[DRIVES];
  TridentOutputFIFO      _output;
  TridentOutputWordTime  _outputWordTime;
  int                    _selectedDrive;
  int                    _sector;
  bool                   _runEnable;
  bool                   _outputHeld;
  bool                   _waitingForSector;
  bool                   _waitingForEmpty;

  bool selectsADrive() const;

  bool isNotOnline() const;

  bool isNotReady() const;

  int flag(bool condition, unsigned short bit) const;

  void stop();

  void updateOutputWakeup();

  void startOutput();

  void releaseOutput();

  void executeTag(unsigned short tag);

  void executeControl(unsigned short tag);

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

  void loadTag(unsigned short word);

  void loadData(unsigned short word);

  void outputWordTime();

  void waitForSector();

  void waitForEmpty();

  void resetInputAndErrors();

  void blockOutput();

  void blockInput();

};


#endif

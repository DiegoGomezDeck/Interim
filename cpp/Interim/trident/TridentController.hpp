#ifndef TridentController_hpp
#define TridentController_hpp

#include "cpu/PriorityEncoder.hpp"
#include "cpu/SIOBoard.hpp"
#include "disk/DiskPack.hpp"
#include "memory/WordFIFO.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentDrive.hpp"
#include "trident/TridentOutputFIFO.hpp"
#include "trident/TridentOutputWordTime.hpp"
#include "trident/TridentReadWordTime.hpp"
#include "trident/TridentSectorPulse.hpp"
#include "trident/TridentTransfer.hpp"


class TridentController : public SIOBoard {
public:
  static const int DRIVES = 8;

private:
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
  static const unsigned short SECTOR_OVERFLOW          = 0001000;
  static const unsigned short OUTPUT_LATE              = 0000400;
  static const unsigned short INPUT_LATE               = 0000200;
  static const unsigned short COMPARE_ERROR            = 0000100;
  static const unsigned short SECTOR_COUNT             = 017;
  static const long long      SECTOR_WORD_TIMES        = 1120;
  static const long long      DISK_WORD_NANOSECONDS    = SECTOR_NANOSECONDS / SECTOR_WORD_TIMES;
  static const int            OUTPUT_WAKEUP_WORDS      = 12;
  static const int            INPUT_WAKEUP_WORDS       = 4;
  static const int            ALWAYS_COMPARED_WORDS    = 2;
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
  static const unsigned short READ                     = 0100;
  static const unsigned short WRITE                    = 0200;
  static const unsigned short START_BIT                = 1;
  static const unsigned short GAP_WORD                 = 0;
  static const int            BEFORE_THE_HEADER        = -1;

  Scheduler* const       _scheduler;
  PriorityEncoder* const _wakeups;
  TridentSectorPulse     _sectorPulse;
  TridentDrive*          _drives[DRIVES];
  TridentOutputFIFO      _output;
  TridentOutputWordTime  _outputWordTime;
  WordFIFO               _input;
  TridentReadWordTime    _readWordTime;
  int                    _selectedDrive;
  int                    _sector;
  bool                   _runEnable;
  bool                   _outputHeld;
  bool                   _waitingForSector;
  bool                   _waitingForEmpty;
  TridentTransfer        _transfer;
  int                    _readWords;
  int                    _readIndex;
  int                    _record;
  int                    _comparedWords;
  bool                   _compareDone;
  bool                   _inputLate;
  bool                   _compareError;
  int                    _writeWords;
  int                    _writeIndex;
  bool                   _outputLate;
  bool                   _sectorOverflow;

  bool isWriting() const;

  bool isCounted() const;

  bool isInARecord() const;

  bool selectsADrive() const;

  TridentDrive* selectedDrive() const;

  bool isNotOnline() const;

  bool isNotReady() const;

  int flag(bool condition, unsigned short bit) const;

  void connectEvents();

  void stop();

  void updateOutputWakeup();

  void startOutput();

  void releaseOutput();

  void executeTag(unsigned short tag);

  void executeControl(unsigned short tag);

  unsigned short takeOutput();

  int writeGapWords() const;

  int startBitGapWords() const;

  long long wordTimes(int words) const;

  int wordsToCount(int gapWords) const;

  int wordsToTheFirstDataWord() const;

  void takeData(unsigned short word, long long skew);

  int wordsWithinTheRecord(int words) const;

  void takeStartBit(unsigned short word);

  void startWrite();

  void writeWord(unsigned short word);

  void endWrite();

  void startRead();

  void readWord();

  void compare(unsigned short word);

  void endRead();

  void loadInput(unsigned short word);

  void updateInputWakeup();

public:
  static const int ECC_WORDS             = 4;
  static const int FIRST_WRITE_GAP_WORDS = 22;
  static const int NEXT_WRITE_GAP_WORDS  = 7;
  static const int FIRST_READ_GAP_WORDS  = 22;
  static const int NEXT_READ_GAP_WORDS   = 7;

  TridentController(Scheduler* scheduler, PriorityEncoder* wakeups);

  ~TridentController();

  void reset();

  void loadPack(int drive, DiskPack* pack);

  TridentDrive* drive(int drive);

  void selectDrive(int drive);

  bool isRunEnabled() const;

  void startf(unsigned short bus);

  void sectorPulse(long long skew);

  unsigned short status() const;

  void loadTag(unsigned short word);

  void loadData(unsigned short word);

  void outputWordTime(long long skew);

  void readWordTime(long long skew);

  int inputCount() const;

  unsigned short takeInput();

  void waitForSector();

  void waitForEmpty();

  void resetInputAndErrors();

  void blockOutput();

  void blockInput();

  void registerEvents();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif

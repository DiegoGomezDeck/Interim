#ifndef DiabloDrive_hpp
#define DiabloDrive_hpp

#include "disk/DiabloModel.hpp"
#include "disk/DiabloModel31.hpp"
#include "disk/DiabloModel44.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class DiabloDrive {
public:
  static const int WORD_TIMES   = DiabloModel44::WORD_TIMES;
  static const int HEADER_WORDS = 2;
  static const int LABEL_WORDS  = 8;
  static const int DATA_WORDS   = 256;

private:
  static const int            HEADER_SYNC                     = 44;
  static const int            LABEL_SYNC                      = 58;
  static const int            DATA_SYNC                       = 78;
  static const unsigned short SYNC_WORD                       = 1;
  static const unsigned short CHECKSUM_SEED                   = 0521;
  static const unsigned short NO_WORD                         = 0;
  static const long long      SEEK_SETTLING_NANOSECONDS       = 15000000;
  static const long long      SEEK_NANOSECONDS_PER_ROOT_TRACK = 8600000;
  static const int            RECORDS                         = 3;
  static const int            DIABLO_31_CYLINDERS             = 203;

  const DiabloModel31 _model31;
  const DiabloModel44 _model44;
  DiskPack*           _pack;
  int                 _cylinder;
  int                 _destinationCylinder;
  bool                _seeking;
  int                 _head;
  int                 _sector;
  bool                _modified;
  int                 _syncWordTimes[RECORDS];
  unsigned short      _words[WORD_TIMES];

  bool isOnPack() const;

  void loadSector();

  void clearWords();

  void loadRecord(DiskRecord record);

  void commitSector();

  void commitRecord(DiskRecord record);

  bool isRecordWord(int wordTime) const;

  bool isRecordWordOf(int wordTime, DiskRecord record) const;

  static long long squareRoot(long long number);

public:
  DiabloDrive();

  static int syncWordTime(DiskRecord record);

  static int wordsOf(DiskRecord record);

  static long long seekNanoseconds(int tracks);

  void loadPack(DiskPack* pack);

  bool isLoaded() const;

  int cylinders() const;

  const DiabloModel& model() const;

  int cylinder() const;

  void moveArmTo(int cylinder);

  void startSeek(int cylinder);

  bool isSeeking() const;

  void endSeek();

  void selectHead(int head);

  void selectSector(int sector);

  unsigned short read(int wordTime) const;

  void startRecord(DiskRecord record, int syncWordTime);

  void write(int wordTime, unsigned short word);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif

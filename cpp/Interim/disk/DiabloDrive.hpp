#ifndef DiabloDrive_hpp
#define DiabloDrive_hpp

#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"


class DiabloDrive {
public:
  static const int WORD_TIMES   = 347;
  static const int HEADER_SYNC  = 44;
  static const int LABEL_SYNC   = 58;
  static const int DATA_SYNC    = 78;
  static const int HEADER_WORDS = 2;
  static const int LABEL_WORDS  = 8;
  static const int DATA_WORDS   = 256;

private:
  static const unsigned short SYNC_WORD     = 1;
  static const unsigned short CHECKSUM_SEED = 0521;
  static const unsigned short NO_WORD       = 0;

  DiskPack*       _pack;
  int             _cylinder;
  int             _head;
  int             _sector;
  bool            _modified;
  unsigned short  _words[WORD_TIMES];

  void loadSector();

  void loadRecord(DiskRecord record, int sync, int words);

  void commitSector();

  void commitRecord(DiskRecord record, int sync, int words);

  static bool isRecordWord(int wordTime);

  static bool isRecordWordOf(int wordTime, int sync, int words);

public:
  DiabloDrive();

  static int syncWordTime(DiskRecord record);

  static int wordsOf(DiskRecord record);

  void loadPack(DiskPack* pack);

  bool isLoaded() const;

  int cylinders() const;

  int cylinder() const;

  void stepTowards(int cylinder);

  void selectHead(int head);

  void selectSector(int sector);

  unsigned short read(int wordTime) const;

  void write(int wordTime, unsigned short word);

};


#endif

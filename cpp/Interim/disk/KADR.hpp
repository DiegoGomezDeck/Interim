#ifndef KADR_hpp
#define KADR_hpp

#include "disk/DiskRecord.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "words/Word16Field.hpp"


class KADR {
private:
  static const unsigned short BUS_8_TO_13  = 0374;
  static const unsigned short A36_A37      = 0377;
  static const unsigned short RECNO_0      = 01;
  static const unsigned short RECNO_1      = 02;
  static const int            READ_ACTION  = 0;
  static const int            CHECK_ACTION = 1;
  static const int            RWC_READ     = 0;
  static const int            RWC_CHECK    = 2;
  static const int            RWC_WRITE    = 3;
  static const int            RECORD_SHIFT = 2;
  static const int            RECORDS      = 3;
  static const int            NEXT_08      = 2;
  static const int            NEXT_09      = 1;

  static const Word16Field C_8_TO_9;
  static const Word16Field C_14;

  unsigned short _word;
  int            _record;
  bool           _dataTransfer;

public:
  KADR();

  void load(unsigned short bus);

  bool xfrdat() const;

  int rwc() const;

  bool isWrite() const;

  int recno() const;

  void increcno();

  bool hasRecord() const;

  DiskRecord record() const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif

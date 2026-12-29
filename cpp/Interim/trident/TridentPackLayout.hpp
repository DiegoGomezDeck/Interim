#ifndef TridentPackLayout_hpp
#define TridentPackLayout_hpp

#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"
#include "trident/TridentDrive.hpp"


class TridentPackLayout {
private:
  static const int WORD_BYTES   = 2;
  static const int HEADER_BYTES = WORD_BYTES * TridentDrive::HEADER_WORDS;
  static const int LABEL_BYTES  = WORD_BYTES * TridentDrive::LABEL_WORDS;

  static int recordOffset(DiskRecord record);

public:
  static const int SKIPPED_BYTES          = 2;
  static const int HEADER_AND_LABEL_BYTES = HEADER_BYTES + LABEL_BYTES;
  static const int DATA_BYTES             = WORD_BYTES * TridentDrive::DATA_WORDS;
  static const int SECTOR_BYTES           = SKIPPED_BYTES + HEADER_AND_LABEL_BYTES + DATA_BYTES;

  static int imageBytes(const PackGeometry& geometry);

  static int offsetInSectorOf(DiskRecord record, int word);

};


#endif

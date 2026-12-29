#ifndef DiabloPackLayout_hpp
#define DiabloPackLayout_hpp

#include "disk/DiabloDrive.hpp"
#include "disk/DiskAddress.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"


class DiabloPackLayout {
private:
  static const int WORD_BYTES    = 2;
  static const int SKIPPED_BYTES = 2;
  static const int HEADER_BYTES  = WORD_BYTES * DiabloDrive::HEADER_WORDS;
  static const int LABEL_BYTES   = WORD_BYTES * DiabloDrive::LABEL_WORDS;
  static const int DATA_BYTES    = WORD_BYTES * DiabloDrive::DATA_WORDS;

  static int recordOffset(DiskRecord record);

public:
  static const int SECTOR_BYTES   = SKIPPED_BYTES + HEADER_BYTES + LABEL_BYTES + DATA_BYTES;
  static const int CYLINDER_BYTES = DiskAddress::CYLINDER_PAGES * SECTOR_BYTES;

  static bool isWholeCylinders(int bytes);

  static PackGeometry geometryOf(int bytes);

  static int offsetOf(int cylinder, int head, int sector, DiskRecord record, int word);

};


#endif

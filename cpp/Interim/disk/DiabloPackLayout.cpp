#include "DiabloPackLayout.hpp"


bool DiabloPackLayout::isWholeCylinders(int bytes) {
  return bytes > 0 && bytes % CYLINDER_BYTES == 0;
}

PackGeometry DiabloPackLayout::geometryOf(int bytes) {
  return PackGeometry(bytes / CYLINDER_BYTES, DiskAddress::HEADS, DiskAddress::TRACK_SECTORS);
}

int DiabloPackLayout::offsetOf(int cylinder, int head, int sector, DiskRecord record, int word) {
  return DiskAddress::vdaOf(cylinder, head, sector) * SECTOR_BYTES + SKIPPED_BYTES + recordOffset(record) + WORD_BYTES * word;
}

int DiabloPackLayout::recordOffset(DiskRecord record) {
  switch (record) {
    case DiskRecord::HEADER:
      return 0;
    case DiskRecord::LABEL:
      return HEADER_BYTES;
    case DiskRecord::DATA:
      return HEADER_BYTES + LABEL_BYTES;
  }
  return 0;
}

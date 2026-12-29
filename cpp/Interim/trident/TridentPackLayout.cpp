#include "TridentPackLayout.hpp"


int TridentPackLayout::imageBytes(const PackGeometry& geometry) {
  return geometry.sectorCount() * SECTOR_BYTES;
}

int TridentPackLayout::offsetInSectorOf(DiskRecord record, int word) {
  return SKIPPED_BYTES + recordOffset(record) + WORD_BYTES * word;
}

int TridentPackLayout::recordOffset(DiskRecord record) {
  switch (record) {
    case DiskRecord::HEADER:
      return 0;
    case DiskRecord::LABEL:
      return HEADER_BYTES;
    case DiskRecord::DATA:
      return HEADER_AND_LABEL_BYTES;
  }
  return 0;
}

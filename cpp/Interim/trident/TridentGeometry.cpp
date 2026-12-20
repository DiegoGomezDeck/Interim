#include "TridentGeometry.hpp"


const TridentGeometry TridentGeometry::T80  = TridentGeometry(815, 5, 9);
const TridentGeometry TridentGeometry::T300 = TridentGeometry(815, 19, 9);

TridentGeometry::TridentGeometry(int cylinders, int heads, int sectors) :
  _cylinders(cylinders),
  _heads(heads),
  _sectors(sectors)
{
}

int TridentGeometry::wordsOf(DiskRecord record) {
  if (record == DiskRecord::HEADER) {
    return HEADER_WORDS;
  }
  if (record == DiskRecord::LABEL) {
    return LABEL_WORDS;
  }
  return DATA_WORDS;
}

int TridentGeometry::cylinders() const {
  return _cylinders;
}

int TridentGeometry::heads() const {
  return _heads;
}

int TridentGeometry::sectors() const {
  return _sectors;
}

int TridentGeometry::sectorIndex(int cylinder, int head, int sector) const {
  return (cylinder * _heads + head) * _sectors + sector;
}

int TridentGeometry::sectorCount() const {
  return _cylinders * _heads * _sectors;
}

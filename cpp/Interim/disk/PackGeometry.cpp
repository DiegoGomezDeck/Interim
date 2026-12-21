#include "PackGeometry.hpp"


const PackGeometry PackGeometry::T80  = PackGeometry(815, 5, 9);
const PackGeometry PackGeometry::T300 = PackGeometry(815, 19, 9);

PackGeometry::PackGeometry(int cylinders, int heads, int sectors) :
  _cylinders(cylinders),
  _heads(heads),
  _sectors(sectors)
{
}

int PackGeometry::cylinders() const {
  return _cylinders;
}

int PackGeometry::heads() const {
  return _heads;
}

int PackGeometry::sectors() const {
  return _sectors;
}

int PackGeometry::sectorIndex(int cylinder, int head, int sector) const {
  return (cylinder * _heads + head) * _sectors + sector;
}

int PackGeometry::sectorCount() const {
  return _cylinders * _heads * _sectors;
}

#include "TwoDiskPack.hpp"


TwoDiskPack::TwoDiskPack(DiskPack* first, DiskPack* second) :
  _first(first),
  _second(second)
{
}

PackGeometry TwoDiskPack::geometry() const {
  const PackGeometry first = _first->geometry();
  return PackGeometry(first.cylinders() + _second->geometry().cylinders(), first.heads(), first.sectors());
}

unsigned short TwoDiskPack::read(int cylinder, int head, int sector, DiskRecord record, int word) const {
  const unsigned short value = packOf(cylinder)->read(cylinderIn(cylinder), head, sector, record, word);
  if (record == DiskRecord::LABEL && (word == NEXT_RDA || word == PREVIOUS_RDA)) {
    return virtualRDA(value);
  }
  return value;
}

void TwoDiskPack::write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) {
  packOf(cylinder)->write(cylinderIn(cylinder), head, sector, record, word, value);
}

bool TwoDiskPack::isOnSecond(int cylinder) const {
  return cylinder >= _first->geometry().cylinders();
}

DiskPack* TwoDiskPack::packOf(int cylinder) const {
  return isOnSecond(cylinder) ? _second : _first;
}

int TwoDiskPack::cylinderIn(int cylinder) const {
  return isOnSecond(cylinder) ? cylinder - _first->geometry().cylinders() : cylinder;
}

unsigned short TwoDiskPack::virtualRDA(unsigned short rda) const {
  if ((rda & DISK) == 0) {
    return rda;
  }
  return (unsigned short) ((rda & ~DISK) + (_first->geometry().cylinders() << CYLINDER_SHIFT));
}

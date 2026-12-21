#include "CountingDiskPack.hpp"


CountingDiskPack::CountingDiskPack(DiskPack* pack, DiskActivity* activity) :
  _pack(pack),
  _activity(activity)
{
}

PackGeometry CountingDiskPack::geometry() const {
  return _pack->geometry();
}

unsigned short CountingDiskPack::read(int cylinder, int head, int sector, DiskRecord record, int word) const {
  _activity->readWord(cylinder, head, sector);
  return _pack->read(cylinder, head, sector, record, word);
}

void CountingDiskPack::write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) {
  _pack->write(cylinder, head, sector, record, word, value);
  _activity->wroteWord(cylinder, head, sector);
}

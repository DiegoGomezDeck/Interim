#include "CountingTridentPack.hpp"


CountingTridentPack::CountingTridentPack(TridentPack* pack, DiskActivity* activity) :
  _pack(pack),
  _activity(activity)
{
}

TridentGeometry CountingTridentPack::geometry() const {
  return _pack->geometry();
}

unsigned short CountingTridentPack::read(int cylinder, int head, int sector, DiskRecord record, int word) const {
  _activity->readWord(cylinder, head, sector);
  return _pack->read(cylinder, head, sector, record, word);
}

void CountingTridentPack::write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) {
  _pack->write(cylinder, head, sector, record, word, value);
  _activity->wroteWord(cylinder, head, sector);
}

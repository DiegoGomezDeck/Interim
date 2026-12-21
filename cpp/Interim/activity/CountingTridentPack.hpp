#ifndef CountingTridentPack_hpp
#define CountingTridentPack_hpp

#include "activity/DiskActivity.hpp"
#include "disk/DiskRecord.hpp"
#include "trident/TridentGeometry.hpp"
#include "trident/TridentPack.hpp"


class CountingTridentPack : public TridentPack {
private:
  TridentPack* const  _pack;
  DiskActivity* const _activity;

public:
  CountingTridentPack(TridentPack* pack, DiskActivity* activity);

  TridentGeometry geometry() const;

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const;

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value);

};


#endif

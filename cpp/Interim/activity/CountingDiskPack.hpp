#ifndef CountingDiskPack_hpp
#define CountingDiskPack_hpp

#include "activity/DiskActivity.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"


class CountingDiskPack : public DiskPack {
private:
  DiskPack* const     _pack;
  DiskActivity* const _activity;

public:
  CountingDiskPack(DiskPack* pack, DiskActivity* activity);

  PackGeometry geometry() const;

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const;

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value);

};


#endif

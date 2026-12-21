#ifndef TwoDiskPack_hpp
#define TwoDiskPack_hpp

#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"


class TwoDiskPack : public DiskPack {
private:
  static const int NEXT_RDA       = 0;
  static const int PREVIOUS_RDA   = 1;
  static const int DISK           = 2;
  static const int CYLINDER_SHIFT = 3;

  DiskPack* const _first;
  DiskPack* const _second;

  bool isOnSecond(int cylinder) const;

  DiskPack* packOf(int cylinder) const;

  int cylinderIn(int cylinder) const;

  unsigned short virtualRDA(unsigned short rda) const;

public:
  TwoDiskPack(DiskPack* first, DiskPack* second);

  PackGeometry geometry() const override;

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override;

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) override;

};


#endif

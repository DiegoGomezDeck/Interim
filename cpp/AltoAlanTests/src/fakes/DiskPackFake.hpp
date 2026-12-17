#ifndef DiskPackFake_hpp
#define DiskPackFake_hpp

#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"


class DiskPackFake : public DiskPack {
private:
  static const int DIABLO_31_CYLINDERS = 203;

public:
  static unsigned short word(int cylinder, int head, int sector, DiskRecord record, int word) {
    return (unsigned short) (((int) record << 14) | (head << 13) | (sector << 9) | ((cylinder & 1) << 8) | word);
  }

  int cylinders() const override {
    return DIABLO_31_CYLINDERS;
  }

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override {
    return DiskPackFake::word(cylinder, head, sector, record, word);
  }
};


#endif

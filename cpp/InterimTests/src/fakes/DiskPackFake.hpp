#ifndef DiskPackFake_hpp
#define DiskPackFake_hpp

#include "disk/DiskAddress.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"

#include <map>


class DiskPackFake : public DiskPack {
private:
  static const int DIABLO_31_CYLINDERS = 203;

  const int                     _cylinders;
  std::map<int, unsigned short> _written;

  static int key(int cylinder, int head, int sector, DiskRecord record, int word) {
    return (((cylinder * 2 + head) * 12 + sector) * 3 + (int) record) * 256 + word;
  }

public:
  DiskPackFake() :
  _cylinders(DIABLO_31_CYLINDERS),
  _written()
  {
  }

  explicit DiskPackFake(int cylinders) :
  _cylinders(cylinders),
  _written()
  {
  }

  static unsigned short word(int cylinder, int head, int sector, DiskRecord record, int word) {
    return (unsigned short) (((int) record << 14) | (head << 13) | (sector << 9) | ((cylinder & 1) << 8) | word);
  }

  PackGeometry geometry() const override {
    return PackGeometry(_cylinders, DiskAddress::HEADS, DiskAddress::TRACK_SECTORS);
  }

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override {
    const std::map<int, unsigned short>::const_iterator found = _written.find(key(cylinder, head, sector, record, word));
    return found == _written.end() ? DiskPackFake::word(cylinder, head, sector, record, word) : found->second;
  }

  int writes() const {
    return (int) _written.size();
  }

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) override {
    _written[key(cylinder, head, sector, record, word)] = value;
  }
};


#endif

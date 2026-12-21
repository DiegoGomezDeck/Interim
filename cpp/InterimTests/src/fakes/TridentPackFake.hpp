#ifndef TridentPackFake_hpp
#define TridentPackFake_hpp

#include "disk/DiskRecord.hpp"
#include "trident/TridentDrive.hpp"
#include "trident/TridentGeometry.hpp"
#include "trident/TridentPack.hpp"

#include <map>


class TridentPackFake : public TridentPack {
private:
  TridentGeometry                     _geometry;
  std::map<long long, unsigned short> _written;

  long long key(int cylinder, int head, int sector, DiskRecord record, int word) const {
    return ((long long) _geometry.sectorIndex(cylinder, head, sector) * 3 + (int) record) * TridentDrive::DATA_WORDS + word;
  }

public:
  explicit TridentPackFake(const TridentGeometry& geometry) :
  _geometry(geometry),
  _written()
  {
  }

  TridentGeometry geometry() const override {
    return _geometry;
  }

  unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const override {
    const std::map<long long, unsigned short>::const_iterator found = _written.find(key(cylinder, head, sector, record, word));
    return found == _written.end() ? 0 : found->second;
  }

  void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) override {
    _written[key(cylinder, head, sector, record, word)] = value;
  }
};


#endif

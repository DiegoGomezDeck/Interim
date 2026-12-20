#ifndef TridentPack_hpp
#define TridentPack_hpp

#include "disk/DiskRecord.hpp"
#include "trident/TridentGeometry.hpp"


class TridentPack {
public:
  virtual ~TridentPack() {
  }

  virtual TridentGeometry geometry() const = 0;

  virtual unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const = 0;

  virtual void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) = 0;

};


#endif

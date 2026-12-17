#ifndef DiskPack_hpp
#define DiskPack_hpp

#include "disk/DiskRecord.hpp"


class DiskPack {
public:
  virtual ~DiskPack() {
  }

  virtual int cylinders() const = 0;

  virtual unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const = 0;

};


#endif

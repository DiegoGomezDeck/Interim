#ifndef DiskPack_hpp
#define DiskPack_hpp

#include "disk/DiskRecord.hpp"


class DiskPack {
public:
  virtual ~DiskPack() {
  }

  virtual int cylinders() const = 0;

  virtual unsigned short read(int cylinder, int head, int sector, DiskRecord record, int word) const = 0;

  virtual void write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) = 0;

};


#endif

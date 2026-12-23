#ifndef PackImage_hpp
#define PackImage_hpp

#include "disk/DiskPack.hpp"

#include <vector>


class PackImage : public DiskPack {
public:
  virtual std::vector<unsigned char> imageOf(int sector) const = 0;

  virtual void replace(int sector, const std::vector<unsigned char>& image) = 0;

};


#endif

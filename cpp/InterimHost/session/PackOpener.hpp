#ifndef PackOpener_hpp
#define PackOpener_hpp

#include "disk/DiskPack.hpp"
#include "disk/PackGeometry.hpp"

#include <string>


class PackOpener {
public:
  virtual ~PackOpener() {
  }

  virtual DiskPack* diabloPack(const std::string& path) = 0;

  virtual DiskPack* tridentPack(const std::string& path, const PackGeometry& geometry) = 0;

  virtual DiskPack* blankTridentPack(const PackGeometry& geometry) = 0;

};


#endif

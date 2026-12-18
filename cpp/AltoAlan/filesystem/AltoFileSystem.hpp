#ifndef AltoFileSystem_hpp
#define AltoFileSystem_hpp

#include "disk/DiskPack.hpp"
#include "filesystem/SysDir.hpp"


class AltoFileSystem {
private:
  const DiskPack* _pack;

public:
  explicit AltoFileSystem(const DiskPack* pack);

  SysDir files() const;

};


#endif

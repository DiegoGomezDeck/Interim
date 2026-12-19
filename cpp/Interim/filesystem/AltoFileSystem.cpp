#include "AltoFileSystem.hpp"


AltoFileSystem::AltoFileSystem(const DiskPack* pack) :
  _pack(pack)
{
}

SysDir AltoFileSystem::files() const {
  return SysDir(_pack);
}

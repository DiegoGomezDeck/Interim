#ifndef PackFileWords_hpp
#define PackFileWords_hpp

#include "disk/DiskPack.hpp"
#include "filesystem/AltoFile.hpp"
#include "filesystem/LeaderPage.hpp"

#include <string>
#include <vector>


class PackFileWords {
private:
  static std::string nameOf(const LeaderPage& leader);

  static bool isOn(const DiskPack& pack, const AltoFile& file);

public:
  static std::vector<unsigned short> of(const DiskPack& pack, const std::string& name);

  static std::string bytesOf(const DiskPack& pack, const std::string& name);

};


#endif

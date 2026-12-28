#include "PackFileWords.hpp"

#include "filesystem/FileWords.hpp"
#include "filesystem/SysDir.hpp"


std::string PackFileWords::nameOf(const LeaderPage& leader) {
  std::string name;
  for (int index = 0; index < leader.nameLength(); index++) {
    name += (char) leader.nameCharacter(index);
  }
  return name;
}

bool PackFileWords::isOn(const DiskPack& pack, const AltoFile& file) {
  return file.leader().cylinder() < pack.geometry().cylinders();
}

std::vector<unsigned short> PackFileWords::of(const DiskPack& pack, const std::string& name) {
  SysDir files(&pack);
  while (files.hasNext()) {
    const AltoFile file = files.next();
    if (isOn(pack, file) && nameOf(file.leaderPage()) == name) {
      const int                   length = file.length();
      std::vector<unsigned short> words;
      FileWords                   data(&pack, file.leader());
      while (data.hasNext() && (int) words.size() * 2 < length) {
        words.push_back(data.next());
      }
      return words;
    }
  }
  return {};
}

std::string PackFileWords::bytesOf(const DiskPack& pack, const std::string& name) {
  std::string bytes;
  for (const unsigned short word : of(pack, name)) {
    bytes += (char) (word >> 8);
    bytes += (char) (word & 0377);
  }
  return bytes;
}

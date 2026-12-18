#include "AltoFileListing.hpp"

#include "filesystem/SysDir.hpp"


std::string AltoFileListing::nameOf(const LeaderPage& leader) {
  std::string name;
  for (int index = 0; index < leader.nameLength(); index++) {
    name += (char) leader.nameCharacter(index);
  }
  return name;
}

std::string AltoFileListing::iso8601Of(const AltoTime& time) {
  return time.isSet() ? time.iso8601() : "";
}

std::string AltoFileListing::line(const AltoFile& file) {
  const LeaderPage leader = file.leaderPage();
  return nameOf(leader) + "," + std::to_string(file.length()) + "," + iso8601Of(leader.created()) + "," + iso8601Of(leader.written());
}

void AltoFileListing::write(const AltoFileSystem& fileSystem, std::ostream& out) {
  SysDir files = fileSystem.files();
  while (files.hasNext()) {
    out << line(files.next()) << "\n";
  }
}

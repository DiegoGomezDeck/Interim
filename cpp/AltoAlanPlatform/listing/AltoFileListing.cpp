#include "AltoFileListing.hpp"

#include "filesystem/AltoTime.hpp"
#include "filesystem/SysDir.hpp"


std::string AltoFileListing::nameOf(const LeaderPage& leader) {
  std::string name;
  for (int index = 0; index < leader.nameLength(); index++) {
    name += (char) leader.nameCharacter(index);
  }
  return name;
}

std::string AltoFileListing::writtenOf(const LeaderPage& leader) {
  const AltoTime written = leader.written();
  return written.isSet() ? written.iso8601() : "";
}

std::string AltoFileListing::line(const AltoFile& file) {
  const LeaderPage leader = file.leaderPage();
  return nameOf(leader) + "," + std::to_string(file.length()) + "," + writtenOf(leader);
}

void AltoFileListing::write(const AltoFileSystem& fileSystem, std::ostream& out) {
  SysDir files = fileSystem.files();
  while (files.hasNext()) {
    out << line(files.next()) << "\n";
  }
}

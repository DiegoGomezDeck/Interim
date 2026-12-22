#include "ChosenFiles.hpp"

#include "TestSite.hpp"

#include <filesystem>


ChosenFiles::ChosenFiles() :
  _count(0)
{
}

std::string ChosenFiles::copyOf(const std::string& file) const {
  const std::string folder = std::to_string(_count++);
  _folder.makeFolder(folder);
  return _folder.write(folder + "/" + std::filesystem::path(file).filename().string(), TestSite::readFile(file));
}

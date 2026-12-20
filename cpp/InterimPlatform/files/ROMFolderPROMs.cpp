#include "ROMFolderPROMs.hpp"

#include <filesystem>


ROMFolderPROMs::ROMFolderPROMs(const std::string& romFolder, const std::string& systemFolder) :
  _systemFolder(romFolder + "/" + systemFolder),
  _system(_systemFolder),
  _shared(romFolder)
{
}

const PROMImageFiles& ROMFolderPROMs::filesOf(const std::string& prom) const {
  return std::filesystem::is_regular_file(std::filesystem::path(_systemFolder) / prom) ? _system : _shared;
}

int ROMFolderPROMs::size(const std::string& prom) const {
  return filesOf(prom).size(prom);
}

unsigned int ROMFolderPROMs::read(const std::string& prom, int address) const {
  return filesOf(prom).read(prom, address);
}

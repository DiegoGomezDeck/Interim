#include "Resources.hpp"

#include <filesystem>


const std::vector<std::string> Resources::ALTO_II_PROMS      = { "U55", "U64", "U65", "U63", "U53", "U60", "U61", "U62", "C0", "C1", "C2", "C3" };
const std::vector<std::string> Resources::DISPATCH_PROMS     = { "ACSOURCE.NEW", "ACSOURCE.OLD" };
const std::vector<std::string> Resources::ALTO_I_PROMS       = altoIPROMs();
const std::string              Resources::ROM_FOLDER         = "restricted/contralto2/ROM/";
const std::string              Resources::XMSMALL            = "restricted/contralto2/Disks/xmsmall.dsk";
const std::string              Resources::GAMES              = "restricted/contralto2/Disks/games.dsk";
const std::string              Resources::MUSIC              = "restricted/contralto2/Disks/music.dsk";
const std::string              Resources::MASTSTLK           = "restricted/disks/diablo/good/maststlk.dsk";
const std::string              Resources::SPRUCE_SERVER      = "restricted/disks/diablo/good/spruce-server.dsk";
const std::string              Resources::SPRUCE_SERVER_T300 = "restricted/disks/trident/spruce-server.dsk300";

Resources::Resources(const std::string& folder) :
  _folder(folder)
{
}

std::vector<std::string> Resources::altoIPROMs() {
  std::vector<std::string> proms;
  for (int prom = 0; prom < 32; prom++) {
    proms.push_back(std::to_string(prom / 8) + std::to_string(prom % 8) + "_23.BIN");
  }
  for (const std::string& constants : { "C0", "C1", "C2", "C3" }) {
    proms.push_back(constants + "_23.BIN");
  }
  return proms;
}

const std::string& Resources::folder() const {
  return _folder;
}

std::string Resources::file(const std::string& relative) const {
  return _folder + "/" + relative;
}

bool Resources::has(const std::string& relative) const {
  return exists(file(relative));
}

bool Resources::exists(const std::string& file) {
  return std::filesystem::exists(file);
}

std::vector<std::string> Resources::promFiles() const {
  std::vector<std::string> files;
  for (const std::string& prom : ALTO_II_PROMS) {
    files.push_back(ROM_FOLDER + "AltoII/" + prom);
  }
  for (const std::string& prom : DISPATCH_PROMS) {
    files.push_back(ROM_FOLDER + prom);
  }
  return files;
}

bool Resources::hasTheAltoIIPROMs() const {
  for (const std::string& prom : promFiles()) {
    if (!has(prom)) {
      return false;
    }
  }
  return true;
}

bool Resources::bootXMSMALL() const {
  return hasTheAltoIIPROMs() && has(XMSMALL);
}

bool Resources::runSpruce() const {
  return hasTheAltoIIPROMs() && has(SPRUCE_SERVER) && has(SPRUCE_SERVER_T300);
}

bool Resources::bootTheAltoI() const {
  for (const std::string& prom : ALTO_I_PROMS) {
    if (!has(ROM_FOLDER + "AltoI/" + prom)) {
      return false;
    }
  }
  return has(ROM_FOLDER + "ACSOURCE.NEW") && has(MUSIC);
}

std::vector<std::string> Resources::unitTestFiles() const {
  if (!bootXMSMALL()) {
    return {};
  }
  std::vector<std::string> files = promFiles();
  files.push_back(XMSMALL);
  return files;
}

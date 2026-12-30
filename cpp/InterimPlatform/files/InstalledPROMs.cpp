#include "InstalledPROMs.hpp"

#include "session/SystemName.hpp"


static const std::string CONTRALTO_2_ROM_FOLDER = "/contralto2/ROM";

InstalledPROMs::InstalledPROMs(const std::string& resources, const std::string& xeroxROMFolder) :
  _resources(resources),
  _xeroxROMFolder(xeroxROMFolder)
{
}

InstalledPROMs InstalledPROMs::withContrAlto2sIn(const std::string& resources, const std::string& restricted) {
  return InstalledPROMs(resources, restricted + CONTRALTO_2_ROM_FOLDER);
}

ROMFolderPROMs InstalledPROMs::of(const Run& run) const {
  return ROMFolderPROMs(run.romFolderIn(_resources, _xeroxROMFolder), SystemName::named(run.systemName()).promFolder());
}

#ifndef InstalledPROMs_hpp
#define InstalledPROMs_hpp

#include "Run.hpp"
#include "files/ROMFolderPROMs.hpp"

#include <string>


class InstalledPROMs {
private:
  const std::string _resources;
  const std::string _xeroxROMFolder;

public:
  InstalledPROMs(const std::string& resources, const std::string& xeroxROMFolder);

  static InstalledPROMs withContrAlto2sIn(const std::string& resources, const std::string& restricted);

  ROMFolderPROMs of(const Run& run) const;

};


#endif

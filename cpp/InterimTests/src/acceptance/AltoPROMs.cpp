#include "AltoPROMs.hpp"

#include "acceptance/AltoIIPROMs.hpp"


ROMFolderPROMs AltoPROMs::of(const AltoSystem& system) {
  return ROMFolderPROMs(AltoIIPROMs::dispatchFolder(), system.promFolder());
}

#ifndef AltoPROMs_hpp
#define AltoPROMs_hpp

#include "files/ROMFolderPROMs.hpp"
#include "system/AltoSystem.hpp"


class AltoPROMs {
public:
  static ROMFolderPROMs of(const AltoSystem& system);

};


#endif

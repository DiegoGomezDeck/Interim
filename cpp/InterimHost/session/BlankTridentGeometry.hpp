#ifndef BlankTridentGeometry_hpp
#define BlankTridentGeometry_hpp

#include "disk/PackGeometry.hpp"

#include <string>


class BlankTridentGeometry {
public:
  static const PackGeometry& named(const std::string& name);

};


#endif

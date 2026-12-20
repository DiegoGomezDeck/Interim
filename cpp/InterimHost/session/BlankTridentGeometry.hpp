#ifndef BlankTridentGeometry_hpp
#define BlankTridentGeometry_hpp

#include "trident/TridentGeometry.hpp"

#include <string>


class BlankTridentGeometry {
public:
  static const TridentGeometry& named(const std::string& name);

};


#endif

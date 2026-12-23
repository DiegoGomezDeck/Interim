#ifndef HeadsPlace_hpp
#define HeadsPlace_hpp

#include "activity/DiabloLights.hpp"

#include <string>
#include <vector>


class HeadsPlace {
private:
  static const size_t CYLINDER_DIGITS = 3;
  static const size_t SECTOR_DIGITS   = 2;

public:
  static std::vector<std::string> of(const DiabloLights& lights);

};


#endif

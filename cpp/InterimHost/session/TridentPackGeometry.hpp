#ifndef TridentPackGeometry_hpp
#define TridentPackGeometry_hpp

#include "disk/PackGeometry.hpp"

#include <string>


class TridentPackGeometry {
private:
  static bool endsWith(const std::string& text, const std::string& ending);

  static const PackGeometry& ofImage(const std::string& path);

public:
  static const PackGeometry& of(const std::string& source);

};


#endif

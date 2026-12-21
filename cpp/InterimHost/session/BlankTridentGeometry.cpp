#include "BlankTridentGeometry.hpp"

#include "BlankTridentPack.hpp"

#include <stdexcept>


const PackGeometry& BlankTridentGeometry::named(const std::string& name) {
  if (name == BlankTridentPack::T80) {
    return PackGeometry::T80;
  }
  if (name == BlankTridentPack::T300) {
    return PackGeometry::T300;
  }
  throw std::invalid_argument("no blank Trident pack is named " + name + ": it is \"" + BlankTridentPack::T80 + "\" or \"" + BlankTridentPack::T300 + "\"");
}

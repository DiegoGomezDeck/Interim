#include "BlankTridentGeometry.hpp"

#include "BlankTridentPack.hpp"

#include <stdexcept>


const TridentGeometry& BlankTridentGeometry::named(const std::string& name) {
  if (name == BlankTridentPack::T80) {
    return TridentGeometry::T80;
  }
  if (name == BlankTridentPack::T300) {
    return TridentGeometry::T300;
  }
  throw std::invalid_argument("no blank Trident pack is named " + name + ": it is \"" + BlankTridentPack::T80 + "\" or \"" + BlankTridentPack::T300 + "\"");
}

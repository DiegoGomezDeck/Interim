#include "TridentPackGeometry.hpp"

#include "BlankTridentPack.hpp"
#include "session/BlankTridentGeometry.hpp"

#include <stdexcept>


const PackGeometry& TridentPackGeometry::of(const std::string& source) {
  return BlankTridentPack::isNamed(source) ? BlankTridentGeometry::named(source) : ofImage(source);
}

const PackGeometry& TridentPackGeometry::ofImage(const std::string& path) {
  if (endsWith(path, ".dsk80")) {
    return PackGeometry::T80;
  }
  if (endsWith(path, ".dsk300")) {
    return PackGeometry::T300;
  }
  throw std::invalid_argument("neither a .dsk80 nor a .dsk300 Trident pack image " + path);
}

bool TridentPackGeometry::endsWith(const std::string& text, const std::string& ending) {
  return text.size() >= ending.size() && text.substr(text.size() - ending.size()) == ending;
}

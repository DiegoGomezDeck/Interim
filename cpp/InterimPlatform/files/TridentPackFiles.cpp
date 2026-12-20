#include "TridentPackFiles.hpp"

#include "BlankTridentPack.hpp"
#include "session/BlankTridentGeometry.hpp"


TridentPackFiles::TridentPackFiles(const std::vector<std::string>& sources) :
  _packs()
{
  for (const std::string& source : sources) {
    _packs.push_back(packOf(source));
  }
}

std::unique_ptr<TridentPackFile> TridentPackFiles::packOf(const std::string& source) {
  if (source.empty()) {
    return nullptr;
  }
  if (BlankTridentPack::isNamed(source)) {
    return std::make_unique<TridentPackFile>(BlankTridentGeometry::named(source));
  }
  return std::make_unique<TridentPackFile>(source);
}

int TridentPackFiles::drives() const {
  return (int) _packs.size();
}

TridentPackFile* TridentPackFiles::pack(int drive) const {
  return _packs.at((size_t) drive).get();
}

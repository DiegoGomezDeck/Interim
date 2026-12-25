#include "TridentPackFiles.hpp"

#include "BlankTridentPack.hpp"
#include "session/BlankTridentGeometry.hpp"

#include <utility>


TridentPackFiles::TridentPackFiles(const std::vector<std::string>& sources) :
  _packs()
{
  for (const std::string& source : sources) {
    _packs.push_back(packOf(source));
  }
}

TridentPackFiles::TridentPackFiles(std::vector<std::unique_ptr<TridentPackFile>> packs) :
  _packs(std::move(packs))
{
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

PackGeometry TridentPackFiles::geometryOf(const std::string& source) {
  return BlankTridentPack::isNamed(source) ? BlankTridentGeometry::named(source) : TridentPackFile::geometryOf(source);
}

int TridentPackFiles::drives() const {
  return (int) _packs.size();
}

TridentPackFile* TridentPackFiles::pack(int drive) const {
  return drive < drives() ? _packs[(size_t) drive].get() : nullptr;
}

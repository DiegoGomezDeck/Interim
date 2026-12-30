#include "TridentPackFiles.hpp"

#include "BlankTridentPack.hpp"
#include "SharedConversions.hpp"
#include "session/BlankTridentGeometry.hpp"



TridentPackFiles::TridentPackFiles() :
  _packs()
{
}

TridentPackFiles::TridentPackFiles(const std::vector<std::string>& sources) :
  TridentPackFiles()
{
  for (const std::string& source : sources) {
    add(createPackOf(source));
  }
}

TridentPackFiles::~TridentPackFiles() {
  for (const TridentPackFile* pack : _packs) {
    delete pack;
  }
}

void TridentPackFiles::add(TridentPackFile* pack) {
  _packs.push_back(pack);
}

TridentPackFile* TridentPackFiles::createPackOf(const std::string& source) {
  if (source.empty()) {
    return nullptr;
  }
  if (BlankTridentPack::isNamed(source)) {
    return new TridentPackFile(BlankTridentGeometry::named(source));
  }
  return new TridentPackFile(source);
}

int TridentPackFiles::drives() const {
  return SharedConversions::toInt(_packs.size());
}

TridentPackFile* TridentPackFiles::pack(int drive) const {
  return drive < drives() ? _packs[SharedConversions::toIndex(drive)] : nullptr;
}

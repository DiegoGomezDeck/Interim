#include "PackChanges.hpp"

#include <zlib.h>


static const std::string ORIGINAL = "original";

PackChanges::PackChanges(const PackImage& original, const PackImage& changed) :
  _blocks()
{
  _blocks.add(ORIGINAL, checksumOf(original));
  for (int sector = 0; sector < original.geometry().sectorCount(); sector++) {
    const std::vector<unsigned char> image = changed.imageOf(sector);
    if (image != original.imageOf(sector)) {
      _blocks.add(std::to_string(sector), image);
    }
  }
}

PackChanges::PackChanges(const std::vector<unsigned char>& bytes) :
  _blocks(bytes)
{
}

std::vector<unsigned char> PackChanges::checksumOf(const PackImage& pack) {
  unsigned long checksum = 0;
  for (int sector = 0; sector < pack.geometry().sectorCount(); sector++) {
    const std::vector<unsigned char> image = pack.imageOf(sector);
    checksum = crc32(checksum, image.data(), (unsigned int) image.size());
  }
  const std::string text = std::to_string(checksum);
  return std::vector<unsigned char>(text.begin(), text.end());
}

bool PackChanges::areOf(const PackImage& pack) const {
  return _blocks.at(ORIGINAL) == checksumOf(pack);
}

void PackChanges::applyTo(PackImage* original) const {
  for (int sector = 0; sector < original->geometry().sectorCount(); sector++) {
    const std::string name = std::to_string(sector);
    if (_blocks.has(name)) {
      original->replace(sector, _blocks.at(name));
    }
  }
}

std::vector<unsigned char> PackChanges::bytes() const {
  return _blocks.bytes();
}

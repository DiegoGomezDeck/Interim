#include "TridentPackFile.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>


TridentPackFile::TridentPackFile(const std::string& path) :
  _geometry(geometryOf(path)),
  _bytes(bytesOf(path, _geometry))
{
}

TridentPackFile::TridentPackFile(const TridentGeometry& geometry) :
  _geometry(geometry),
  _bytes(imageBytes(geometry), 0)
{
}

TridentGeometry TridentPackFile::geometryOf(const std::string& path) {
  if (endsWith(path, ".dsk80")) {
    return TridentGeometry::T80;
  }
  if (endsWith(path, ".dsk300")) {
    return TridentGeometry::T300;
  }
  throw std::runtime_error("neither a .dsk80 nor a .dsk300 Trident pack image " + path);
}

bool TridentPackFile::endsWith(const std::string& path, const std::string& extension) {
  return path.size() >= extension.size() && path.compare(path.size() - extension.size(), extension.size(), extension) == 0;
}

std::vector<unsigned char> TridentPackFile::bytesOf(const std::string& path, const TridentGeometry& geometry) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("no Trident pack image file " + path);
  }
  const std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  if (bytes.size() != imageBytes(geometry)) {
    throw std::runtime_error("Trident pack image " + path + " holds " + std::to_string(bytes.size()) + " bytes, not the " +
                             std::to_string(imageBytes(geometry)) + " of its geometry");
  }
  return bytes;
}

size_t TridentPackFile::imageBytes(const TridentGeometry& geometry) {
  return (size_t) geometry.sectorCount() * SECTOR_BYTES;
}

TridentGeometry TridentPackFile::geometry() const {
  return _geometry;
}

size_t TridentPackFile::offset(int cylinder, int head, int sector, DiskRecord record, int word) const {
  const size_t sectorOffset = (size_t) _geometry.sectorIndex(cylinder, head, sector) * SECTOR_BYTES;
  return sectorOffset + (size_t) (SKIPPED_BYTES + recordOffset(record) + WORD_BYTES * word);
}

unsigned short TridentPackFile::read(int cylinder, int head, int sector, DiskRecord record, int word) const {
  const size_t low = offset(cylinder, head, sector, record, word);
  return (unsigned short) (_bytes.at(low) | (_bytes.at(low + 1) << 8));
}

void TridentPackFile::write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) {
  const size_t low = offset(cylinder, head, sector, record, word);
  _bytes.at(low)     = (unsigned char) (value & 0xFF);
  _bytes.at(low + 1) = (unsigned char) (value >> 8);
}

const std::vector<unsigned char>& TridentPackFile::bytes() const {
  return _bytes;
}

int TridentPackFile::recordOffset(DiskRecord record) {
  switch (record) {
    case DiskRecord::HEADER:
      return 0;
    case DiskRecord::LABEL:
      return HEADER_BYTES;
    case DiskRecord::DATA:
      return HEADER_BYTES + LABEL_BYTES;
  }
  return 0;
}

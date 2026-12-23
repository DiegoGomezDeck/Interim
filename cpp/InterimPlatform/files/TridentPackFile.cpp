#include "TridentPackFile.hpp"

#include "files/GzipFile.hpp"

#include <algorithm>
#include <stdexcept>


TridentPackFile::TridentPackFile(const std::string& path) :
  _geometry(geometryOf(path)),
  _headersAndLabels((size_t) _geometry.sectorCount() * HEADER_AND_LABEL_BYTES, 0),
  _data((size_t) _geometry.sectorCount())
{
  GzipFile image(path);
  if (!image.isOpen()) {
    throw std::runtime_error("no Trident pack image file " + path);
  }
  readImage(&image, path);
}

TridentPackFile::TridentPackFile(const PackGeometry& geometry) :
  _geometry(geometry),
  _headersAndLabels((size_t) _geometry.sectorCount() * HEADER_AND_LABEL_BYTES, 0),
  _data((size_t) _geometry.sectorCount())
{
}

TridentPackFile::TridentPackFile(const PackGeometry& geometry, ByteSource* image, const std::string& name) :
  TridentPackFile(geometry)
{
  readImage(image, name);
}

PackGeometry TridentPackFile::geometryOf(const std::string& path) {
  if (endsWith(path, ".dsk80")) {
    return PackGeometry::T80;
  }
  if (endsWith(path, ".dsk300")) {
    return PackGeometry::T300;
  }
  throw std::runtime_error("neither a .dsk80 nor a .dsk300 Trident pack image " + path);
}

bool TridentPackFile::endsWith(const std::string& path, const std::string& extension) {
  return path.size() >= extension.size() && path.compare(path.size() - extension.size(), extension.size(), extension) == 0;
}

void TridentPackFile::readImage(ByteSource* image, const std::string& name) {
  std::vector<unsigned char> bytes(SECTOR_BYTES);
  size_t                     read = 0;
  for (int sector = 0; sector < _geometry.sectorCount() && image->read(bytes.data(), SECTOR_BYTES) == SECTOR_BYTES; sector++) {
    replace(sector, bytes);
    read += SECTOR_BYTES;
  }
  read += bytesLeftIn(image);
  if (read != imageBytes(_geometry)) {
    throw std::runtime_error("Trident pack image " + name + " holds " + std::to_string(read) + " bytes, not the " + std::to_string(imageBytes(_geometry)) +
                             " of its geometry");
  }
}

size_t TridentPackFile::bytesLeftIn(ByteSource* image) {
  std::vector<unsigned char> bytes(SECTOR_BYTES);
  size_t                     left = 0;
  size_t                     read = 0;
  while ((read = image->read(bytes.data(), SECTOR_BYTES)) > 0) {
    left += read;
  }
  return left;
}

void TridentPackFile::replace(int sector, const std::vector<unsigned char>& image) {
  const size_t headerAndLabel = SKIPPED_BYTES;
  const size_t data           = SKIPPED_BYTES + HEADER_AND_LABEL_BYTES;
  std::copy(image.begin() + headerAndLabel, image.begin() + data, _headersAndLabels.begin() + (long) sector * HEADER_AND_LABEL_BYTES);
  _data[(size_t) sector].clear();
  if (!isZero(image, data, DATA_BYTES)) {
    _data[(size_t) sector].assign(image.begin() + data, image.end());
  }
}

size_t TridentPackFile::imageBytes(const PackGeometry& geometry) {
  return (size_t) geometry.sectorCount() * SECTOR_BYTES;
}

PackGeometry TridentPackFile::geometry() const {
  return _geometry;
}

size_t TridentPackFile::headerAndLabelOffset(int sector, DiskRecord record, int word) const {
  return (size_t) sector * HEADER_AND_LABEL_BYTES + (size_t) (recordOffset(record) + WORD_BYTES * word);
}

unsigned short TridentPackFile::read(int cylinder, int head, int sector, DiskRecord record, int word) const {
  const int index = _geometry.sectorIndex(cylinder, head, sector);
  if (record != DiskRecord::DATA) {
    return wordAt(_headersAndLabels, headerAndLabelOffset(index, record, word));
  }
  const std::vector<unsigned char>& data = _data.at((size_t) index);
  return data.empty() ? 0 : wordAt(data, (size_t) (WORD_BYTES * word));
}

void TridentPackFile::write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) {
  const int index = _geometry.sectorIndex(cylinder, head, sector);
  if (record != DiskRecord::DATA) {
    storeWord(&_headersAndLabels, headerAndLabelOffset(index, record, word), value);
    return;
  }
  std::vector<unsigned char>& data = _data.at((size_t) index);
  if (data.empty() && value == 0) {
    return;
  }
  if (data.empty()) {
    data.assign(DATA_BYTES, 0);
  }
  storeWord(&data, (size_t) (WORD_BYTES * word), value);
}

std::vector<unsigned char> TridentPackFile::imageOf(int sector) const {
  std::vector<unsigned char>        image(SECTOR_BYTES, 0);
  const std::vector<unsigned char>& data = _data[(size_t) sector];
  const auto                        held = _headersAndLabels.begin() + (long) sector * HEADER_AND_LABEL_BYTES;
  std::copy(held, held + HEADER_AND_LABEL_BYTES, image.begin() + SKIPPED_BYTES);
  std::copy(data.begin(), data.end(), image.begin() + SKIPPED_BYTES + HEADER_AND_LABEL_BYTES);
  return image;
}

std::vector<unsigned char> TridentPackFile::bytes() const {
  std::vector<unsigned char> image;
  image.reserve(imageBytes(_geometry));
  for (int sector = 0; sector < _geometry.sectorCount(); sector++) {
    const std::vector<unsigned char> bytes = imageOf(sector);
    image.insert(image.end(), bytes.begin(), bytes.end());
  }
  return image;
}

void TridentPackFile::addTo(Deflater* deflater) const {
  for (int sector = 0; sector < _geometry.sectorCount(); sector++) {
    deflater->add(imageOf(sector));
  }
}

size_t TridentPackFile::heldBytes() const {
  size_t held = _headersAndLabels.size();
  for (const std::vector<unsigned char>& data : _data) {
    held += data.size();
  }
  return held;
}

int TridentPackFile::recordOffset(DiskRecord record) {
  switch (record) {
    case DiskRecord::HEADER:
      return 0;
    case DiskRecord::LABEL:
      return HEADER_BYTES;
    case DiskRecord::DATA:
      return HEADER_AND_LABEL_BYTES;
  }
  return 0;
}

bool TridentPackFile::isZero(const std::vector<unsigned char>& bytes, size_t first, size_t count) {
  for (size_t index = first; index < first + count; index++) {
    if (bytes[index] != 0) {
      return false;
    }
  }
  return true;
}

unsigned short TridentPackFile::wordAt(const std::vector<unsigned char>& bytes, size_t low) {
  return (unsigned short) (bytes.at(low) | (bytes.at(low + 1) << 8));
}

void TridentPackFile::storeWord(std::vector<unsigned char>* bytes, size_t low, unsigned short value) {
  bytes->at(low)     = (unsigned char) (value & 0xFF);
  bytes->at(low + 1) = (unsigned char) (value >> 8);
}

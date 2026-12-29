#include "TridentPackFile.hpp"

#include "files/GzipFile.hpp"
#include "session/TridentPackGeometry.hpp"
#include "trident/TridentPackLayout.hpp"

#include <algorithm>
#include <stdexcept>


TridentPackFile::TridentPackFile(const std::string& path) :
  _geometry(TridentPackGeometry::of(path)),
  _headersAndLabels((size_t) _geometry.sectorCount() * TridentPackLayout::HEADER_AND_LABEL_BYTES, 0),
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
  _headersAndLabels((size_t) _geometry.sectorCount() * TridentPackLayout::HEADER_AND_LABEL_BYTES, 0),
  _data((size_t) _geometry.sectorCount())
{
}

TridentPackFile::TridentPackFile(const PackGeometry& geometry, ByteSource* image, const std::string& name) :
  TridentPackFile(geometry)
{
  readImage(image, name);
}

void TridentPackFile::readImage(ByteSource* image, const std::string& name) {
  std::vector<unsigned char> bytes(TridentPackLayout::SECTOR_BYTES);
  size_t                     read = 0;
  for (int sector = 0; sector < _geometry.sectorCount() && image->read(bytes.data(), TridentPackLayout::SECTOR_BYTES) == TridentPackLayout::SECTOR_BYTES; sector++) {
    replace(sector, bytes);
    read += TridentPackLayout::SECTOR_BYTES;
  }
  read += bytesLeftIn(image);
  const size_t expected = (size_t) TridentPackLayout::imageBytes(_geometry);
  if (read != expected) {
    throw std::runtime_error("Trident pack image " + name + " holds " + std::to_string(read) + " bytes, not the " + std::to_string(expected) +
                             " of its geometry");
  }
}

size_t TridentPackFile::bytesLeftIn(ByteSource* image) {
  std::vector<unsigned char> bytes(TridentPackLayout::SECTOR_BYTES);
  size_t                     left = 0;
  size_t                     read = 0;
  while ((read = image->read(bytes.data(), TridentPackLayout::SECTOR_BYTES)) > 0) {
    left += read;
  }
  return left;
}

void TridentPackFile::replace(int sector, const std::vector<unsigned char>& image) {
  const size_t headerAndLabel = TridentPackLayout::SKIPPED_BYTES;
  const size_t data           = TridentPackLayout::SKIPPED_BYTES + TridentPackLayout::HEADER_AND_LABEL_BYTES;
  std::copy(image.begin() + headerAndLabel, image.begin() + data, _headersAndLabels.begin() + (long) sector * TridentPackLayout::HEADER_AND_LABEL_BYTES);
  _data[(size_t) sector].clear();
  if (!isZero(image, data, TridentPackLayout::DATA_BYTES)) {
    _data[(size_t) sector].assign(image.begin() + data, image.end());
  }
}

PackGeometry TridentPackFile::geometry() const {
  return _geometry;
}

size_t TridentPackFile::headerAndLabelOffset(int sector, DiskRecord record, int word) const {
  return (size_t) sector * TridentPackLayout::HEADER_AND_LABEL_BYTES + (size_t) (TridentPackLayout::offsetInSectorOf(record, word) - TridentPackLayout::SKIPPED_BYTES);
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
    data.assign(TridentPackLayout::DATA_BYTES, 0);
  }
  storeWord(&data, (size_t) (WORD_BYTES * word), value);
}

std::vector<unsigned char> TridentPackFile::imageOf(int sector) const {
  std::vector<unsigned char>        image(TridentPackLayout::SECTOR_BYTES, 0);
  const std::vector<unsigned char>& data = _data[(size_t) sector];
  const auto                        held = _headersAndLabels.begin() + (long) sector * TridentPackLayout::HEADER_AND_LABEL_BYTES;
  std::copy(held, held + TridentPackLayout::HEADER_AND_LABEL_BYTES, image.begin() + TridentPackLayout::SKIPPED_BYTES);
  std::copy(data.begin(), data.end(), image.begin() + TridentPackLayout::SKIPPED_BYTES + TridentPackLayout::HEADER_AND_LABEL_BYTES);
  return image;
}

std::vector<unsigned char> TridentPackFile::bytes() const {
  std::vector<unsigned char> image;
  image.reserve((size_t) TridentPackLayout::imageBytes(_geometry));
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

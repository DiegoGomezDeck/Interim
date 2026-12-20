#include "TridentPackFile.hpp"

#include <algorithm>
#include <stdexcept>


TridentPackFile::TridentPackFile(const std::string& path) :
  _geometry(geometryOf(path)),
  _headersAndLabels((size_t) _geometry.sectorCount() * HEADER_AND_LABEL_BYTES, 0),
  _data((size_t) _geometry.sectorCount())
{
  readImage(path);
}

TridentPackFile::TridentPackFile(const TridentGeometry& geometry) :
  _geometry(geometry),
  _headersAndLabels((size_t) _geometry.sectorCount() * HEADER_AND_LABEL_BYTES, 0),
  _data((size_t) _geometry.sectorCount())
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

void TridentPackFile::readImage(const std::string& path) {
  gzFile image = gzopen(path.c_str(), "rb");
  if (image == NULL) {
    throw std::runtime_error("no Trident pack image file " + path);
  }
  gzbuffer(image, READ_BUFFER_BYTES);
  std::vector<unsigned char> bytes(SECTOR_BYTES);
  size_t                     read = 0;
  for (int sector = 0; sector < _geometry.sectorCount() && gzread(image, bytes.data(), SECTOR_BYTES) == SECTOR_BYTES; sector++) {
    readSector(sector, bytes);
    read += SECTOR_BYTES;
  }
  read += bytesLeftIn(image);
  gzclose(image);
  if (read != imageBytes(_geometry)) {
    throw std::runtime_error("Trident pack image " + path + " holds " + std::to_string(read) + " bytes, not the " + std::to_string(imageBytes(_geometry)) +
                             " of its geometry");
  }
}

size_t TridentPackFile::bytesLeftIn(gzFile image) {
  std::vector<unsigned char> bytes(SECTOR_BYTES);
  size_t                     left = 0;
  int                        read = 0;
  while ((read = gzread(image, bytes.data(), SECTOR_BYTES)) > 0) {
    left += (size_t) read;
  }
  return left;
}

void TridentPackFile::readSector(int sector, const std::vector<unsigned char>& bytes) {
  const size_t headerAndLabel = SKIPPED_BYTES;
  const size_t data           = SKIPPED_BYTES + HEADER_AND_LABEL_BYTES;
  std::copy(bytes.begin() + headerAndLabel, bytes.begin() + data, _headersAndLabels.begin() + (long) sector * HEADER_AND_LABEL_BYTES);
  if (!isZero(bytes, data, DATA_BYTES)) {
    _data[(size_t) sector].assign(bytes.begin() + data, bytes.end());
  }
}

size_t TridentPackFile::imageBytes(const TridentGeometry& geometry) {
  return (size_t) geometry.sectorCount() * SECTOR_BYTES;
}

TridentGeometry TridentPackFile::geometry() const {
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

std::vector<unsigned char> TridentPackFile::bytes() const {
  std::vector<unsigned char> image(imageBytes(_geometry), 0);
  for (int sector = 0; sector < _geometry.sectorCount(); sector++) {
    const size_t headerAndLabel = (size_t) sector * SECTOR_BYTES + SKIPPED_BYTES;
    const size_t held           = (size_t) sector * HEADER_AND_LABEL_BYTES;
    std::copy(_headersAndLabels.begin() + (long) held, _headersAndLabels.begin() + (long) (held + HEADER_AND_LABEL_BYTES), image.begin() + (long) headerAndLabel);
    const std::vector<unsigned char>& data = _data[(size_t) sector];
    std::copy(data.begin(), data.end(), image.begin() + (long) (headerAndLabel + HEADER_AND_LABEL_BYTES));
  }
  return image;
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

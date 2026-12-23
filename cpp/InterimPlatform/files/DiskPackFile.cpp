#include "DiskPackFile.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>


DiskPackFile::DiskPackFile(const std::string& path) :
  _bytes(bytesOf(path))
{
}

DiskPackFile::DiskPackFile(const std::vector<unsigned char>& image) :
  _bytes(image)
{
}

std::vector<unsigned char> DiskPackFile::bytesOf(const std::string& path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("no disk pack image file " + path);
  }
  std::vector<unsigned char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
  requireWholeCylinders(path, bytes.size());
  return bytes;
}

void DiskPackFile::requireWholeCylinders(const std::string& path, size_t bytes) {
  if (bytes == 0 || bytes % CYLINDER_BYTES != 0) {
    throw std::runtime_error("disk pack image " + path + " holds " + std::to_string(bytes) + " bytes, not one or more cylinders of " + std::to_string(CYLINDER_BYTES));
  }
}

PackGeometry DiskPackFile::geometry() const {
  return PackGeometry((int) _bytes.size() / CYLINDER_BYTES, DiskAddress::HEADS, DiskAddress::TRACK_SECTORS);
}

size_t DiskPackFile::offset(int cylinder, int head, int sector, DiskRecord record, int word) {
  const int sectorOffset = DiskAddress(cylinder, head, sector).vda() * SECTOR_BYTES;
  return (size_t) (sectorOffset + SKIPPED_BYTES + recordOffset(record) + WORD_BYTES * word);
}

unsigned short DiskPackFile::read(int cylinder, int head, int sector, DiskRecord record, int word) const {
  const size_t low = offset(cylinder, head, sector, record, word);
  return (unsigned short) (_bytes.at(low) | (_bytes.at(low + 1) << 8));
}

void DiskPackFile::write(int cylinder, int head, int sector, DiskRecord record, int word, unsigned short value) {
  const size_t low = offset(cylinder, head, sector, record, word);
  _bytes.at(low)     = (unsigned char) (value & 0xFF);
  _bytes.at(low + 1) = (unsigned char) (value >> 8);
}

std::vector<unsigned char> DiskPackFile::imageOf(int sector) const {
  const auto first = _bytes.begin() + (long) sector * SECTOR_BYTES;
  return std::vector<unsigned char>(first, first + SECTOR_BYTES);
}

void DiskPackFile::replace(int sector, const std::vector<unsigned char>& image) {
  std::copy(image.begin(), image.end(), _bytes.begin() + (long) sector * SECTOR_BYTES);
}

const std::vector<unsigned char>& DiskPackFile::bytes() const {
  return _bytes;
}

int DiskPackFile::recordOffset(DiskRecord record) {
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

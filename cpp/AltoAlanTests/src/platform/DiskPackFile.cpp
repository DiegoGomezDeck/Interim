#include "DiskPackFile.hpp"

#include <fstream>
#include <iterator>
#include <stdexcept>


DiskPackFile::DiskPackFile(const std::string& path) :
  _bytes(bytesOf(path))
{
}

std::vector<unsigned char> DiskPackFile::bytesOf(const std::string& path) {
  std::ifstream file(path, std::ios::binary);
  if (!file) {
    throw std::runtime_error("no disk pack image file " + path);
  }
  return std::vector<unsigned char>((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

int DiskPackFile::cylinders() const {
  return (int) _bytes.size() / (HEADS * TRACK_SECTORS * SECTOR_BYTES);
}

unsigned short DiskPackFile::read(int cylinder, int head, int sector, DiskRecord record, int word) const {
  const int    sectorOffset = ((cylinder * HEADS + head) * TRACK_SECTORS + sector) * SECTOR_BYTES;
  const size_t offset       = (size_t) (sectorOffset + SKIPPED_BYTES + recordOffset(record) + 2 * word);
  return (unsigned short) (_bytes.at(offset) | (_bytes.at(offset + 1) << 8));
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

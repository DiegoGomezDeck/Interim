#include "doctest.h"

#include "DiskPackImage.hpp"
#include "disk/DiskRecord.hpp"
#include "files/DiskPackFile.hpp"

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>


static const int SECTOR_BYTES   = 534;
static const int TRACK_SECTORS  = 12;
static const int HEADS          = 2;
static const int CYLINDER_BYTES = HEADS * TRACK_SECTORS * SECTOR_BYTES;

static std::string writeTemporaryPack(const std::string& name, const std::vector<unsigned char>& bytes) {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "AltoAlanEmscriptenTests-DiskPackImage";
  std::filesystem::create_directories(folder);
  const std::filesystem::path path = folder / name;
  std::ofstream file(path, std::ios::binary);
  file.write((const char*) bytes.data(), (std::streamsize) bytes.size());
  return path.string();
}

static std::vector<unsigned char> numberedBytes(size_t size) {
  std::vector<unsigned char> bytes(size);
  for (size_t i = 0; i < size; i++) {
    bytes[i] = i % SECTOR_BYTES < 2 ? 0 : (unsigned char) (i * 7 + 3);
  }
  return bytes;
}

TEST_CASE("DiskPackImage writes a pack as the .dsk image DiskPackFile reads: an image read gives back the same bytes, one skipped zero word per sector") {
  const std::vector<unsigned char> bytes = numberedBytes(2 * CYLINDER_BYTES);
  const DiskPackFile               pack(writeTemporaryPack("numbered.dsk", bytes));
  CHECK(DiskPackImage::of(pack) == bytes);
}

TEST_CASE("DiskPackImage writes what was written into the pack, which an image read again gives back") {
  const std::vector<unsigned char> bytes = numberedBytes(CYLINDER_BYTES);
  DiskPackFile                     pack(writeTemporaryPack("written.dsk", bytes));
  pack.write(0, 1, 2, DiskRecord::LABEL, 3, 0x5678);
  pack.write(0, 1, 11, DiskRecord::DATA, 255, 0x9ABC);
  const std::vector<unsigned char> image = DiskPackImage::of(pack);
  const DiskPackFile               again(writeTemporaryPack("written-again.dsk", image));
  CHECK(image.size() == bytes.size());
  CHECK(again.read(0, 1, 2, DiskRecord::LABEL, 3)   == 0x5678);
  CHECK(again.read(0, 1, 11, DiskRecord::DATA, 255) == 0x9ABC);
  CHECK(again.read(0, 1, 2, DiskRecord::LABEL, 2)   == pack.read(0, 1, 2, DiskRecord::LABEL, 2));
}

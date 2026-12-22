#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "files/DiskPackFile.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>


static const int SECTOR_BYTES   = 534;
static const int TRACK_SECTORS  = 12;
static const int HEADS          = 2;
static const int CYLINDER_BYTES = HEADS * TRACK_SECTORS * SECTOR_BYTES;

static std::string writeTemporaryPack(const std::string& name, const std::string& bytes) {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "InterimTests-DiskPackFile";
  std::filesystem::create_directories(folder);
  const std::filesystem::path path = folder / name;
  std::ofstream file(path, std::ios::binary);
  file << bytes;
  return path.string();
}

TEST_CASE("DiskPackFile reads a Diablo pack image as ContrAlto 2 loads it: per cylinder, head and sector, 534 bytes of one skipped word, 2 header, 8 label and 256 data words, low byte first") {
  const int   cylinders = 2;
  std::string bytes(cylinders * CYLINDER_BYTES, '\0');
  const int   sector    = ((1 * HEADS + 1) * TRACK_SECTORS + 2) * SECTOR_BYTES;
  bytes[(size_t) (sector + 2 + 2)]          = '\x34';
  bytes[(size_t) (sector + 2 + 3)]          = '\x12';
  bytes[(size_t) (sector + 2 + 4 + 6)]      = '\x78';
  bytes[(size_t) (sector + 2 + 4 + 7)]      = '\x56';
  bytes[(size_t) (sector + 2 + 20 + 510)]   = '\xBC';
  bytes[(size_t) (sector + 2 + 20 + 511)]   = '\x9A';
  const DiskPackFile pack(writeTemporaryPack("two-cylinders.dsk", bytes));
  CHECK(pack.geometry().cylinders() == cylinders);
  CHECK(pack.geometry().heads()     == HEADS);
  CHECK(pack.geometry().sectors()   == TRACK_SECTORS);
  CHECK(pack.read(1, 1, 2, DiskRecord::HEADER, 1) == 0x1234);
  CHECK(pack.read(1, 1, 2, DiskRecord::LABEL, 3)  == 0x5678);
  CHECK(pack.read(1, 1, 2, DiskRecord::DATA, 255) == 0x9ABC);
  CHECK(pack.read(1, 1, 2, DiskRecord::HEADER, 0) == 0);
}

TEST_CASE("DiskPackFile writes into its copy of the image, never into the file: reads give back the word written, the file keeps its bytes") {
  std::string       bytes(CYLINDER_BYTES, '\0');
  const std::string path = writeTemporaryPack("one-cylinder.dsk", bytes);
  DiskPackFile      pack(path);
  pack.write(0, 1, 2, DiskRecord::LABEL, 3, 0x5678);
  pack.write(0, 1, 2, DiskRecord::DATA, 255, 0x9ABC);
  CHECK(pack.read(0, 1, 2, DiskRecord::LABEL, 3)  == 0x5678);
  CHECK(pack.read(0, 1, 2, DiskRecord::DATA, 255) == 0x9ABC);
  CHECK(pack.read(0, 1, 2, DiskRecord::LABEL, 2)  == 0);
  CHECK(DiskPackFile(path).read(0, 1, 2, DiskRecord::LABEL, 3) == 0);
}

TEST_CASE("DiskPackFile gives its copy of the image as the .dsk it reads, with what was written into it") {
  std::string bytes(CYLINDER_BYTES, '\0');
  bytes[(size_t) (2 * SECTOR_BYTES + 2 + 4 + 6)] = '\x11';
  DiskPackFile pack(writeTemporaryPack("given.dsk", bytes));
  CHECK(pack.bytes() == std::vector<unsigned char>(bytes.begin(), bytes.end()));
  pack.write(0, 1, 2, DiskRecord::LABEL, 3, 0x5678);
  pack.write(0, 1, 11, DiskRecord::DATA, 255, 0x9ABC);
  const std::vector<unsigned char>& image = pack.bytes();
  const DiskPackFile                again(writeTemporaryPack("given-again.dsk", std::string(image.begin(), image.end())));
  CHECK(image.size() == bytes.size());
  CHECK(again.read(0, 0, 2, DiskRecord::LABEL, 3)   == 0x0011);
  CHECK(again.read(0, 1, 2, DiskRecord::LABEL, 3)   == 0x5678);
  CHECK(again.read(0, 1, 11, DiskRecord::DATA, 255) == 0x9ABC);
}

TEST_CASE("DiskPackFile is made from an image in memory too, as a snapshot holds one") {
  std::vector<unsigned char> image((size_t) CYLINDER_BYTES, 0);
  image[2] = 0x07;
  const DiskPackFile pack(image);
  CHECK(pack.geometry().cylinders() == 1);
  CHECK(pack.read(0, 0, 0, DiskRecord::HEADER, 0) == 7);
  CHECK(pack.bytes() == image);
}

TEST_CASE("DiskPackFile refuses a missing image") {
  CHECK_THROWS_AS(DiskPackFile("/nonexistent/Interim/missing.dsk"), std::runtime_error);
}

TEST_CASE("DiskPackFile refuses an image that is not one or more whole cylinders, and says its bytes") {
  const std::string stray = writeTemporaryPack("stray.dsk", std::string(100, '\0'));
  const std::string empty = writeTemporaryPack("empty.dsk", "");
  const std::string tail  = writeTemporaryPack("tail.dsk", std::string(CYLINDER_BYTES + 1, '\0'));
  CHECK_THROWS_WITH_AS(DiskPackFile{stray}, ("disk pack image " + stray + " holds 100 bytes, not one or more cylinders of 12816").c_str(), std::runtime_error);
  CHECK_THROWS_WITH_AS(DiskPackFile{empty}, ("disk pack image " + empty + " holds 0 bytes, not one or more cylinders of 12816").c_str(), std::runtime_error);
  CHECK_THROWS_WITH_AS(DiskPackFile{tail}, ("disk pack image " + tail + " holds 12817 bytes, not one or more cylinders of 12816").c_str(), std::runtime_error);
}

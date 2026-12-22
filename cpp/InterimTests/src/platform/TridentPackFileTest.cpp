#include "doctest.h"

#include "disk/DiskRecord.hpp"
#include "disk/PackGeometry.hpp"
#include "files/Deflater.hpp"
#include "files/Inflater.hpp"
#include "files/TridentPackFile.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
#include <zlib.h>


static const int    SECTOR_BYTES           = 2074;
static const int    T80_TRACKS             = 815 * 5;
static const size_t T80_IMAGE_BYTES        = 76063950;
static const size_t HEADER_AND_LABEL_BYTES = 24;
static const size_t DATA_BYTES             = 2048;
static const size_t T80_SECTORS            = 815 * 5 * 9;
static const size_t T300_SECTORS           = 815 * 19 * 9;

static std::string writeTemporaryTridentPack(const std::string& name, const std::string& bytes) {
  const std::filesystem::path folder = std::filesystem::temp_directory_path() / "InterimTests-TridentPackFile";
  std::filesystem::create_directories(folder);
  const std::filesystem::path path = folder / name;
  std::ofstream file(path, std::ios::binary);
  file << bytes;
  return path.string();
}

TEST_CASE("TridentPackFile sizes an image as ContrAlto 2 does: 2074 bytes a sector, 76063950 for a T-80 and 289043010 for a T-300") {
  CHECK(TridentPackFile::imageBytes(PackGeometry::T80)  == T80_IMAGE_BYTES);
  CHECK(TridentPackFile::imageBytes(PackGeometry::T300) == 289043010);
}

TEST_CASE("TridentPackFile makes a blank pack of a geometry: every word 0, an image of the geometry's size") {
  const TridentPackFile pack(PackGeometry::T80);
  CHECK(pack.geometry().heads()                               == 5);
  CHECK(pack.bytes().size()                                   == T80_IMAGE_BYTES);
  CHECK(pack.read(814, 4, 8, DiskRecord::DATA, 1023)          == 0);
  CHECK(TridentPackFile(PackGeometry::T300).bytes().size() == 289043010);
}

TEST_CASE("TridentPackFile holds a data record only once a word of it is other than 0, so a blank T-300 pack holds its headers and labels, 24 bytes a sector, and not its 289043010 bytes") {
  TridentPackFile pack(PackGeometry::T300);
  CHECK(pack.heldBytes() == T300_SECTORS * HEADER_AND_LABEL_BYTES);
  pack.write(814, 18, 8, DiskRecord::DATA, 0, 0);
  CHECK(pack.heldBytes() == T300_SECTORS * HEADER_AND_LABEL_BYTES);
  pack.write(814, 18, 8, DiskRecord::DATA, 0, 0x1234);
  pack.write(814, 18, 8, DiskRecord::DATA, 1023, 0x5678);
  CHECK(pack.heldBytes()                               == T300_SECTORS * HEADER_AND_LABEL_BYTES + DATA_BYTES);
  CHECK(pack.read(814, 18, 8, DiskRecord::DATA, 0)    == 0x1234);
  CHECK(pack.read(814, 18, 8, DiskRecord::DATA, 1023) == 0x5678);
  CHECK(pack.read(814, 18, 7, DiskRecord::DATA, 0)    == 0);
}

TEST_CASE("TridentPackFile lays a word out as ContrAlto 2 does: per cylinder, head and sector, one skipped word, 2 header, 10 label and 1024 data words, low byte first") {
  TridentPackFile pack(PackGeometry::T80);
  const size_t    sector = (size_t) ((1 * 5 + 2) * 9 + 3) * SECTOR_BYTES;
  pack.write(1, 2, 3, DiskRecord::HEADER, 1, 0x1234);
  pack.write(1, 2, 3, DiskRecord::LABEL, 9, 0x5678);
  pack.write(1, 2, 3, DiskRecord::DATA, 1023, 0x9ABC);
  const std::vector<unsigned char>& bytes = pack.bytes();
  CHECK(bytes[sector + 2 + 2]                    == 0x34);
  CHECK(bytes[sector + 2 + 3]                    == 0x12);
  CHECK(bytes[sector + 2 + 4 + 18]               == 0x78);
  CHECK(bytes[sector + 2 + 4 + 19]               == 0x56);
  CHECK(bytes[sector + 2 + 24 + 2046]            == 0xBC);
  CHECK(bytes[sector + 2 + 24 + 2047]            == 0x9A);
  CHECK(pack.read(1, 2, 3, DiskRecord::LABEL, 9) == 0x5678);
}

TEST_CASE("TridentPackFile reads a .dsk80 as a T-80 pack, into its own copy of the image") {
  std::string  bytes(T80_IMAGE_BYTES, '\0');
  const size_t sector = (size_t) (T80_TRACKS * 9 - 1) * SECTOR_BYTES;
  bytes[sector + 2 + 24 + 2046] = '\xBC';
  bytes[sector + 2 + 24 + 2047] = '\x9A';
  const std::string path = writeTemporaryTridentPack("last-word.dsk80", bytes);
  TridentPackFile   pack(path);
  CHECK(pack.geometry().heads()                      == 5);
  CHECK(pack.read(814, 4, 8, DiskRecord::DATA, 1023) == 0x9ABC);
  pack.write(814, 4, 8, DiskRecord::DATA, 1023, 0x1111);
  CHECK(TridentPackFile(path).read(814, 4, 8, DiskRecord::DATA, 1023) == 0x9ABC);
}

TEST_CASE("TridentPackFile reads from an image only the data records that are not all 0, so spruce-server.dsk300 takes about 45 MB and not 289 MB") {
  std::string  bytes(T80_IMAGE_BYTES, '\0');
  const size_t sector = (size_t) (T80_TRACKS * 9 - 1) * SECTOR_BYTES;
  bytes[sector + 2]             = '\x01';
  bytes[sector + 2 + 24 + 2047] = '\x9A';
  const TridentPackFile pack(writeTemporaryTridentPack("one-data-record.dsk80", bytes));
  CHECK(pack.heldBytes()                             == T80_SECTORS * HEADER_AND_LABEL_BYTES + DATA_BYTES);
  CHECK(pack.read(814, 4, 8, DiskRecord::HEADER, 0)  == 0x0001);
  CHECK(pack.read(814, 4, 8, DiskRecord::DATA, 1023) == 0x9A00);
}

static std::string writeCompressedTridentPack(const std::string& name, const std::string& bytes) {
  const std::string path       = writeTemporaryTridentPack(name, "");
  gzFile            compressed = gzopen(path.c_str(), "wb");
  gzwrite(compressed, bytes.data(), (unsigned int) bytes.size());
  gzclose(compressed);
  return path;
}

TEST_CASE("TridentPackFile reads an image compressed with gzip, under the image's own name, as the web and iOS hosts carry a Trident pack") {
  std::string  bytes(T80_IMAGE_BYTES, '\0');
  const size_t sector = (size_t) (T80_TRACKS * 9 - 1) * SECTOR_BYTES;
  bytes[sector + 2 + 24 + 2046] = '\xBC';
  bytes[sector + 2 + 24 + 2047] = '\x9A';
  const TridentPackFile pack(writeCompressedTridentPack("compressed.dsk80", bytes));
  CHECK(pack.read(814, 4, 8, DiskRecord::DATA, 1023) == 0x9ABC);
  CHECK_THROWS_AS(TridentPackFile(writeCompressedTridentPack("compressed-sector.dsk80", std::string(SECTOR_BYTES, '\0'))), std::runtime_error);
  CHECK_THROWS_AS(TridentPackFile(writeCompressedTridentPack("compressed-extra.dsk80", bytes + "x")), std::runtime_error);
}

TEST_CASE("TridentPackFile refuses an image whose size is not its geometry's, as ContrAlto 2 does, a name that is neither .dsk80 nor .dsk300, and a missing image") {
  CHECK_THROWS_AS(TridentPackFile(writeTemporaryTridentPack("one-sector.dsk80", std::string(SECTOR_BYTES, '\0'))), std::runtime_error);
  CHECK_THROWS_AS(TridentPackFile(writeTemporaryTridentPack("one-sector.dsk300", std::string(SECTOR_BYTES, '\0'))), std::runtime_error);
  CHECK_THROWS_AS(TridentPackFile(writeTemporaryTridentPack("one-sector.dsk", std::string(SECTOR_BYTES, '\0'))), std::runtime_error);
  CHECK_THROWS_AS(TridentPackFile("/nonexistent/Interim/missing.dsk300"), std::runtime_error);
}

TEST_CASE("TridentPackFile adds its image to a Deflater sector by sector, and is made again from the compressed image, holding no more than it did") {
  TridentPackFile pack(PackGeometry::T80);
  Deflater        deflater;
  pack.write(1, 2, 3, DiskRecord::LABEL, 9, 0x5678);
  pack.write(814, 4, 8, DiskRecord::DATA, 1023, 0x9ABC);
  pack.addTo(&deflater);
  const std::vector<unsigned char> compressed = deflater.finish();
  Inflater                         image(compressed);
  const TridentPackFile            again(PackGeometry::T80, &image, "saved");
  CHECK((Inflater::inflated(compressed) == pack.bytes()));
  CHECK((again.bytes() == pack.bytes()));
  CHECK(again.heldBytes() == pack.heldBytes());
}

TEST_CASE("TridentPackFile refuses a compressed image of another geometry, by the name it is given") {
  Deflater deflater;
  TridentPackFile(PackGeometry::T80).addTo(&deflater);
  Inflater image(deflater.finish());
  CHECK_THROWS_WITH_AS(TridentPackFile(PackGeometry::T300, &image, "saved"), "Trident pack image saved holds 76063950 bytes, not the 289043010 of its geometry", std::runtime_error);
}

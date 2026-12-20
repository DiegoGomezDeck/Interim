#include "doctest.h"

#include "hashing/Adler32.hpp"
#include "hashing/CRC32.hpp"
#include "images/PNGEncoder.hpp"

#include <string>
#include <vector>


static std::vector<unsigned char> slice(const std::vector<unsigned char>& bytes, size_t from, size_t count) {
  return std::vector<unsigned char>(bytes.begin() + (long) from, bytes.begin() + (long) (from + count));
}

static std::vector<unsigned char> bytesOf(const std::string& text) {
  return std::vector<unsigned char>(text.begin(), text.end());
}

static unsigned int bigEndian(const std::vector<unsigned char>& bytes, size_t at) {
  return ((unsigned int) bytes[at] << 24) | ((unsigned int) bytes[at + 1] << 16) | ((unsigned int) bytes[at + 2] << 8) | bytes[at + 3];
}

static unsigned int crcOf(const std::vector<unsigned char>& bytes) {
  CRC32 crc;
  crc.add(bytes);
  return crc.value();
}

static unsigned int adlerOf(const std::vector<unsigned char>& bytes) {
  Adler32 adler;
  adler.add(bytes);
  return adler.value();
}

TEST_CASE("PNGEncoder writes a 1-bit grayscale PNG (PNG spec, ISO 15948): signature, IHDR, one IDAT of a zlib stream of stored deflate blocks, IEND; each chunk with its length and CRC") {
  const int                        width     = 1;
  const int                        height    = 1;
  const std::vector<unsigned char> white     = { 0x80 };
  const std::vector<unsigned char> signature = { 0x89, 'P', 'N', 'G', '\r', '\n', 0x1A, '\n' };
  const std::vector<unsigned char> header    = { 'I', 'H', 'D', 'R', 0, 0, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0 };
  const std::vector<unsigned char> scanlines = { 0, 0x80 };
  const std::vector<unsigned char> zlib      = { 0x78, 0x01, 0x01, 0x02, 0x00, 0xFD, 0xFF, 0, 0x80 };
  const std::vector<unsigned char> png       = PNGEncoder::encode(width, height, white);
  const size_t                     ihdr      = signature.size();
  const size_t                     idat      = ihdr + 4 + header.size() + 4;
  const size_t                     zlibBytes = zlib.size() + 4;
  const size_t                     iend      = idat + 4 + 4 + zlibBytes + 4;
  CHECK(slice(png, 0, signature.size()) == signature);
  CHECK(bigEndian(png, ihdr) == header.size() - 4);
  CHECK(slice(png, ihdr + 4, header.size()) == header);
  CHECK(bigEndian(png, ihdr + 4 + header.size()) == crcOf(header));
  CHECK(bigEndian(png, idat) == zlibBytes);
  CHECK(slice(png, idat + 4, 4) == bytesOf("IDAT"));
  CHECK(slice(png, idat + 8, zlib.size()) == zlib);
  CHECK(bigEndian(png, idat + 8 + zlib.size()) == adlerOf(scanlines));
  CHECK(bigEndian(png, idat + 8 + zlibBytes) == crcOf(slice(png, idat + 4, 4 + zlibBytes)));
  CHECK(bigEndian(png, iend) == 0u);
  CHECK(slice(png, iend + 4, 4) == bytesOf("IEND"));
  CHECK(bigEndian(png, iend + 8) == crcOf(bytesOf("IEND")));
  CHECK(png.size() == iend + 12);
}

TEST_CASE("PNGEncoder splits the scanlines into stored blocks of at most 65535 bytes, the last one final") {
  const int                        width         = 8;
  const int                        height        = 40000;
  const std::vector<unsigned char> rows(height, 0xFF);
  const size_t                     zlibAt        = 8 + 25 + 8;
  const size_t                     secondBlockAt = zlibAt + 2 + 5 + 65535;
  const std::vector<unsigned char> png           = PNGEncoder::encode(width, height, rows);
  CHECK(png[zlibAt + 2] == 0);
  CHECK(png[zlibAt + 3] == 0xFF);
  CHECK(png[zlibAt + 4] == 0xFF);
  CHECK(png[secondBlockAt] == 1);
  CHECK(png[secondBlockAt + 1] + 256 * png[secondBlockAt + 2] == 2 * height - 65535);
}

TEST_CASE("PNGEncoder given the pixels per metre writes them in a pHYs chunk after IHDR, the same along both axes, the metre as its unit (PNG spec, ISO 15948, 11.3.5.3)") {
  const int                        pixelsPerMetre = 15118;
  const std::vector<unsigned char> white          = { 0x80 };
  const std::vector<unsigned char> physical       = { 'p', 'H', 'Y', 's', 0, 0, 0x3B, 0x0E, 0, 0, 0x3B, 0x0E, 1 };
  const size_t                     phys           = 8 + 25;
  const std::vector<unsigned char> png            = PNGEncoder::encode(1, 1, pixelsPerMetre, white);
  CHECK(bigEndian(png, phys) == physical.size() - 4);
  CHECK(slice(png, phys + 4, physical.size()) == physical);
  CHECK(bigEndian(png, phys + 4 + physical.size()) == crcOf(physical));
  CHECK(slice(png, phys + 4 + physical.size() + 8, 4) == bytesOf("IDAT"));
}

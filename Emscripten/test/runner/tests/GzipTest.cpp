#include "doctest.h"

#include "Gzip.hpp"

#include <cstring>
#include <string>
#include <zlib.h>


static std::string gunzipped(const std::string& gzip, size_t size) {
  std::string bytes(size, '\0');
  z_stream    stream;
  std::memset(&stream, 0, sizeof stream);
  inflateInit2(&stream, 15 + 16);
  stream.next_in   = reinterpret_cast<Bytef*>(const_cast<char*>(gzip.data()));
  stream.avail_in  = static_cast<uInt>(gzip.size());
  stream.next_out  = reinterpret_cast<Bytef*>(&bytes[0]);
  stream.avail_out = static_cast<uInt>(bytes.size());
  inflate(&stream, Z_FINISH);
  bytes.resize(stream.total_out);
  inflateEnd(&stream);
  return bytes;
}

TEST_CASE("Gzip compresses bytes into a gzip stream, as a .gz file on the server holds them") {
  const std::string bytes = std::string(100000, '\0') + "Trident";
  const std::string gzip  = Gzip::of(bytes);
  CHECK(gzip.compare(0, 2, "\x1F\x8B") == 0);
  CHECK(gzip.size() < 1000);
  CHECK(gunzipped(gzip, bytes.size() + 1) == bytes);
}

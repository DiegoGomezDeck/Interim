#include "Gzip.hpp"

#include <cstring>
#include <zlib.h>


std::string Gzip::of(const std::string& bytes) {
  z_stream stream;
  std::memset(&stream, 0, sizeof stream);
  deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, 15 + 16, 8, Z_DEFAULT_STRATEGY);
  std::string gzip(deflateBound(&stream, static_cast<uLong>(bytes.size())), '\0');
  stream.next_in   = reinterpret_cast<Bytef*>(const_cast<char*>(bytes.data()));
  stream.avail_in  = static_cast<uInt>(bytes.size());
  stream.next_out  = reinterpret_cast<Bytef*>(&gzip[0]);
  stream.avail_out = static_cast<uInt>(gzip.size());
  deflate(&stream, Z_FINISH);
  gzip.resize(stream.total_out);
  deflateEnd(&stream);
  return gzip;
}

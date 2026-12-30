#include "Inflater.hpp"

#include <stdexcept>
#include <zlib.h>


Inflater::Inflater(const std::vector<unsigned char>& compressed) :
  _compressed(compressed),
  _stream(new z_stream()),
  _ended(false)
{
  _stream->next_in  = const_cast<unsigned char*>(_compressed.data());
  _stream->avail_in = (unsigned int) _compressed.size();
  if (inflateInit(_stream) != Z_OK) {
    throw std::runtime_error("no memory to decompress");
  }
}

Inflater::~Inflater() {
  inflateEnd(_stream);
  delete _stream;
}

size_t Inflater::read(unsigned char* bytes, size_t count) {
  _stream->next_out  = bytes;
  _stream->avail_out = (unsigned int) count;
  while (_stream->avail_out > 0 && !_ended) {
    const int result = inflate(_stream, Z_NO_FLUSH);
    if (result != Z_OK && result != Z_STREAM_END) {
      throw std::runtime_error("the compressed bytes are damaged");
    }
    _ended = result == Z_STREAM_END;
  }
  return count - _stream->avail_out;
}

std::vector<unsigned char> Inflater::inflated(const std::vector<unsigned char>& compressed) {
  Inflater                   inflater(compressed);
  std::vector<unsigned char> bytes;
  size_t                     held = 0;
  do {
    held = bytes.size();
    bytes.resize(held + CHUNK_BYTES);
    bytes.resize(held + inflater.read(bytes.data() + held, CHUNK_BYTES));
  } while (bytes.size() == held + CHUNK_BYTES);
  return bytes;
}

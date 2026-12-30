#include "Deflater.hpp"

#include <stdexcept>
#include <zlib.h>


Deflater::Deflater() :
  _stream(new z_stream()),
  _compressed()
{
  if (deflateInit(_stream, Z_DEFAULT_COMPRESSION) != Z_OK) {
    throw std::runtime_error("no memory to compress");
  }
}

Deflater::~Deflater() {
  deflateEnd(_stream);
  delete _stream;
}

void Deflater::add(const std::vector<unsigned char>& bytes) {
  _stream->next_in  = const_cast<unsigned char*>(bytes.data());
  _stream->avail_in = (unsigned int) bytes.size();
  deflatePending(Z_NO_FLUSH);
}

std::vector<unsigned char> Deflater::finish() {
  deflatePending(Z_FINISH);
  return _compressed;
}

void Deflater::deflatePending(int flush) {
  do {
    const size_t held = _compressed.size();
    _compressed.resize(held + CHUNK_BYTES);
    _stream->next_out  = _compressed.data() + held;
    _stream->avail_out = (unsigned int) CHUNK_BYTES;
    deflate(_stream, flush);
    _compressed.resize(held + CHUNK_BYTES - _stream->avail_out);
  } while (_stream->avail_out == 0);
}

std::vector<unsigned char> Deflater::compressed(const std::vector<unsigned char>& bytes) {
  Deflater deflater;
  deflater.add(bytes);
  return deflater.finish();
}

#include "GzipFile.hpp"

#include <algorithm>


GzipFile::GzipFile(const std::string& path) :
  _file(gzopen(path.c_str(), "rb"))
{
  if (isOpen()) {
    gzbuffer(_file, BUFFER_BYTES);
  }
}

GzipFile::~GzipFile() {
  if (isOpen()) {
    gzclose(_file);
  }
}

bool GzipFile::isOpen() const {
  return _file != NULL;
}

size_t GzipFile::read(unsigned char* bytes, size_t count) {
  return (size_t) std::max(gzread(_file, bytes, (unsigned int) count), 0);
}

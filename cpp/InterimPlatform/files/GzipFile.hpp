#ifndef GzipFile_hpp
#define GzipFile_hpp

#include "files/ByteSource.hpp"

#include <string>
#include <zlib.h>


class GzipFile : public ByteSource {
private:
  static const int BUFFER_BYTES = 1 << 20;

  const gzFile _file;

public:
  explicit GzipFile(const std::string& path);

  ~GzipFile() override;

  GzipFile(const GzipFile&) = delete;

  GzipFile& operator=(const GzipFile&) = delete;

  bool isOpen() const;

  size_t read(unsigned char* bytes, size_t count) override;

};


#endif

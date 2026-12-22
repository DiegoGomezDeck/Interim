#ifndef Deflater_hpp
#define Deflater_hpp

#include <vector>
#include <zlib.h>


class Deflater {
private:
  static const size_t CHUNK_BYTES = 1 << 16;

  z_stream                   _stream;
  std::vector<unsigned char> _compressed;

  void deflatePending(int flush);

public:
  Deflater();

  ~Deflater();

  Deflater(const Deflater&) = delete;

  Deflater& operator=(const Deflater&) = delete;

  void add(const std::vector<unsigned char>& bytes);

  std::vector<unsigned char> finish();

  static std::vector<unsigned char> compressed(const std::vector<unsigned char>& bytes);

};


#endif

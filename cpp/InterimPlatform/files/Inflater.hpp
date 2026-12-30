#ifndef Inflater_hpp
#define Inflater_hpp

#include "files/ByteSource.hpp"

#include <stddef.h>
#include <vector>


struct z_stream_s;

class Inflater : public ByteSource {
private:
  static const size_t CHUNK_BYTES = 1 << 16;

  const std::vector<unsigned char> _compressed;
  z_stream_s* const                _stream;
  bool                             _ended;

public:
  explicit Inflater(const std::vector<unsigned char>& compressed);

  ~Inflater();

  Inflater(const Inflater&) = delete;

  Inflater& operator=(const Inflater&) = delete;

  size_t read(unsigned char* bytes, size_t count) override;

  static std::vector<unsigned char> inflated(const std::vector<unsigned char>& compressed);

};


#endif

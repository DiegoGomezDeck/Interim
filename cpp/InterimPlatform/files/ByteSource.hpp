#ifndef ByteSource_hpp
#define ByteSource_hpp

#include <stddef.h>


class ByteSource {
public:
  virtual ~ByteSource() {
  }

  virtual size_t read(unsigned char* bytes, size_t count) = 0;

};


#endif

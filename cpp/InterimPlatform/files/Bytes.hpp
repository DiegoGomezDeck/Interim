#ifndef Bytes_hpp
#define Bytes_hpp

#include <stddef.h>
#include <string>
#include <vector>


class Bytes {
public:
  static std::vector<unsigned char> ofText(const std::string& text);

  static std::string textOf(const std::vector<unsigned char>& bytes);

  static std::vector<unsigned char> part(const std::vector<unsigned char>& bytes, size_t first, size_t count);

};


#endif

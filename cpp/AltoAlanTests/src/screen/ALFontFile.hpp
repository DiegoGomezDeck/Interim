#ifndef ALFontFile_hpp
#define ALFontFile_hpp

#include "screen/ALFont.hpp"

#include <string>


class ALFontFile {
private:
  static const int BYTE_BITS = 8;

public:
  static ALFont read(const std::string& path);

};


#endif

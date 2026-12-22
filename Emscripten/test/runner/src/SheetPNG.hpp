#ifndef SheetPNG_hpp
#define SheetPNG_hpp

#include "JSON.hpp"

#include <string>


class SheetPNG {
private:
  static std::string chunk(const std::string& type, const std::string& data);

public:
  static std::string bytes();

  static JSON byteList();

};


#endif

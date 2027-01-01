#ifndef BootKeyName_hpp
#define BootKeyName_hpp

#include "input/AltoKey.hpp"

#include <string>


class BootKeyName {
public:
  static AltoKey named(const std::string& name);

};


#endif

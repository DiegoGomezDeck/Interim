#ifndef SystemName_hpp
#define SystemName_hpp

#include "system/AltoSystem.hpp"

#include <string>


class SystemName {
public:
  static const AltoSystem& named(const std::string& name);

};


#endif

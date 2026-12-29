#ifndef DrawnDevicesObject_Emscripten_hpp
#define DrawnDevicesObject_Emscripten_hpp

#include "room/DrawnDevice.hpp"

#include <emscripten/val.h>
#include <vector>


class DrawnDevicesObject_Emscripten {
public:
  static emscripten::val of(const std::vector<DrawnDevice>& devices);

};


#endif

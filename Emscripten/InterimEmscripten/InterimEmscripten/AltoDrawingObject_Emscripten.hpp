#ifndef AltoDrawingObject_Emscripten_hpp
#define AltoDrawingObject_Emscripten_hpp

#include "room/DrawnBox.hpp"

#include <emscripten/val.h>
#include <vector>


class AltoDrawingObject_Emscripten {
public:
  static emscripten::val of(const std::vector<DrawnBox>& boxes);

};


#endif

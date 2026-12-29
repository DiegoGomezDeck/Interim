#ifndef AltoDrawingObject_Emscripten_hpp
#define AltoDrawingObject_Emscripten_hpp

#include "room/BoxShadow.hpp"
#include "room/DrawnBox.hpp"

#include <emscripten/val.h>
#include <vector>


class AltoDrawingObject_Emscripten {
private:
  static emscripten::val shadowOf(const BoxShadow& shadow);

public:
  static emscripten::val of(const std::vector<DrawnBox>& boxes);

};


#endif

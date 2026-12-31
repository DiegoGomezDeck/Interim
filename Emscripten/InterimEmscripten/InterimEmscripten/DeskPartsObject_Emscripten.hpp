#ifndef DeskPartsObject_Emscripten_hpp
#define DeskPartsObject_Emscripten_hpp

#include "room/DeskPart.hpp"

#include <emscripten/val.h>
#include <vector>


class DeskPartsObject_Emscripten {
public:
  static emscripten::val of(const std::vector<DeskPart>& parts);

};


#endif

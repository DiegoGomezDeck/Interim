#ifndef HelpPlacesObject_Emscripten_hpp
#define HelpPlacesObject_Emscripten_hpp

#include "room/HelpPlace.hpp"

#include <emscripten/val.h>
#include <vector>


class HelpPlacesObject_Emscripten {
public:
  static emscripten::val of(const std::vector<HelpPlace>& places);

};


#endif

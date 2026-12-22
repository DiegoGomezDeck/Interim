#ifndef BackgroundObject_Emscripten_hpp
#define BackgroundObject_Emscripten_hpp

#include "Background.hpp"

#include <emscripten/val.h>


class BackgroundObject_Emscripten {
public:
  static void addTo(emscripten::val* object, const Background& background);

};


#endif

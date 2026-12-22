#ifndef RectObject_Emscripten_hpp
#define RectObject_Emscripten_hpp

#include "panels/PageRect.hpp"

#include <emscripten/val.h>


class RectObject_Emscripten {
public:
  static emscripten::val of(const PageRect& rect);

  static PageRect read(const emscripten::val& object);

};


#endif

#ifndef Credits_Emscripten_hpp
#define Credits_Emscripten_hpp

#include <emscripten/val.h>


class Credits_Emscripten {
public:
  Credits_Emscripten() = delete;

  static emscripten::val credits();

};


#endif

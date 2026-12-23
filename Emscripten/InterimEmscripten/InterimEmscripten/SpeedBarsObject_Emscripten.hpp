#ifndef SpeedBarsObject_Emscripten_hpp
#define SpeedBarsObject_Emscripten_hpp

#include "panels/SpeedBars.hpp"
#include "session/Speed.hpp"

#include <emscripten/val.h>


class SpeedBarsObject_Emscripten {
private:
  static emscripten::val barOf(const SpeedBars& bars, int bar);

public:
  static emscripten::val of(const SpeedBars& bars, const Speed& now);

};


#endif

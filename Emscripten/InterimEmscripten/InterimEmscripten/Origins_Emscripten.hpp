#ifndef Origins_Emscripten_hpp
#define Origins_Emscripten_hpp

#include "Room.hpp"
#include "credits/Origin.hpp"

#include <emscripten/val.h>

#include <vector>


class Origins_Emscripten {
private:
  static emscripten::val listOf(const std::vector<Origin>& origins);

public:
  Origins_Emscripten() = delete;

  static emscripten::val origins();

  static emscripten::val of(const Room& room);

};


#endif

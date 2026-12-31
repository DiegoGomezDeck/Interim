#ifndef TypingObject_Emscripten_hpp
#define TypingObject_Emscripten_hpp

#include "hytype/HyTypeWork.hpp"
#include "room/TypingPlace.hpp"

#include <emscripten/val.h>

#include <vector>


class TypingObject_Emscripten {
private:
  static emscripten::val of(const TypingPlace& place);

public:
  static emscripten::val of(const std::vector<TypingPlace>& places);

  static emscripten::val of(const HyTypeWork& work);

};


#endif

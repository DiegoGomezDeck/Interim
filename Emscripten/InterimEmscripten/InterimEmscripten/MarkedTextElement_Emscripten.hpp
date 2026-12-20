#ifndef MarkedTextElement_Emscripten_hpp
#define MarkedTextElement_Emscripten_hpp

#include "panels/MarkedRun.hpp"

#include <emscripten/val.h>

#include <string>


class MarkedTextElement_Emscripten {
private:
  static emscripten::val nodeOf(const MarkedRun& run);

public:
  static void show(emscripten::val element, const std::string& text);

};


#endif

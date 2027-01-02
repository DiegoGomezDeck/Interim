#ifndef HelpText_Emscripten_hpp
#define HelpText_Emscripten_hpp

#include "help/HelpText.hpp"

#include <emscripten/val.h>

#include <string>


class HelpText_Emscripten {
public:
  static emscripten::val sections(const std::string& fragment);

  static HelpText whole(const std::string& fragment, const emscripten::val& sections);

  static std::string description(const std::string& fragment, const emscripten::val& sections);

  static std::string html(const std::string& fragment, const emscripten::val& sections, const emscripten::val& labels);

};


#endif

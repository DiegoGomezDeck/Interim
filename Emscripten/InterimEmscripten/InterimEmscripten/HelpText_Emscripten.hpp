#ifndef HelpText_Emscripten_hpp
#define HelpText_Emscripten_hpp

#include <emscripten/val.h>

#include <string>


class HelpText_Emscripten {
public:
  static emscripten::val sections(const std::string& fragment);

  static emscripten::val turns(const std::string& fragment, const emscripten::val& sections, const emscripten::val& labels, const emscripten::val& commands, const std::string& snapshotFile);

  static std::string html(const std::string& fragment, const emscripten::val& sections, const emscripten::val& labels);

};


#endif

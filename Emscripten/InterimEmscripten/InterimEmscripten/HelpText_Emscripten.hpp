#ifndef HelpText_Emscripten_hpp
#define HelpText_Emscripten_hpp

#include <emscripten/val.h>

#include <string>


class HelpText_Emscripten {
private:
  static const int NO_TURN = -1;

public:
  static emscripten::val sections(const std::string& fragment);

  static emscripten::val turns(const std::string& fragment, const emscripten::val& sections, const emscripten::val& labels, const emscripten::val& commands, const std::string& snapshotFile);

  static int turnOf(const emscripten::val& machines, int machine, int current);

  static std::string html(const std::string& fragment, const emscripten::val& sections, const emscripten::val& labels);

};


#endif

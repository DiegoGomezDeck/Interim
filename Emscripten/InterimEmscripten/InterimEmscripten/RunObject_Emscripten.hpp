#ifndef RunObject_Emscripten_hpp
#define RunObject_Emscripten_hpp

#include "Run.hpp"
#include "RunCommand.hpp"
#include "panels/InfoLine.hpp"

#include <emscripten/val.h>

#include <string>
#include <vector>


class RunObject_Emscripten {
private:
  static const std::string NO_UDP;

  static emscripten::val devicesOf(const std::vector<InfoLine>& devices);

  static emscripten::val commandsOf(const std::vector<RunCommand>& commands);

  static emscripten::val tridentsOf(const std::vector<std::string>& tridents);

  static emscripten::val problem(const std::string& problem);

public:
  static emscripten::val of(const Run& run);

  static emscripten::val inTheBrowser(const std::string& owner, const Run& run);

};


#endif

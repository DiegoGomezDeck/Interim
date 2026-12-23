#ifndef LobbyIconObjects_Emscripten_hpp
#define LobbyIconObjects_Emscripten_hpp

#include "room/LobbyIcon.hpp"

#include <emscripten/val.h>

#include <vector>


class LobbyIconObjects_Emscripten {
public:
  static emscripten::val of(const std::vector<LobbyIcon>& icons);

};


#endif

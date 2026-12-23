#ifndef LobbySelection_Emscripten_hpp
#define LobbySelection_Emscripten_hpp

#include "LauncherRooms_Emscripten.hpp"
#include "LauncherRuns_Emscripten.hpp"
#include "room/LobbySelection.hpp"

#include <emscripten/val.h>

#include <string>


class LobbySelection_Emscripten {
private:
  LobbySelection _selection;

  static LobbySelection selectionOf(const LauncherRooms_Emscripten& rooms, const LauncherRuns_Emscripten& runs);

public:
  LobbySelection_Emscripten(const LauncherRooms_Emscripten& rooms, const LauncherRuns_Emscripten& runs);

  emscripten::val filters() const;

  std::string filter() const;

  void choose(const std::string& filter);

  std::string text() const;

  void search(const std::string& text);

  bool shows(int card) const;

  std::string commandFoundIn(int card) const;

};


#endif

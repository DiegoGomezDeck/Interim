#include "LobbySelection_Emscripten.hpp"

#include "LobbyIconObjects_Emscripten.hpp"

#include <vector>


LobbySelection_Emscripten::LobbySelection_Emscripten(const LauncherRooms_Emscripten& rooms, const LauncherRuns_Emscripten& runs) :
  _selection(selectionOf(rooms, runs))
{
}

LobbySelection LobbySelection_Emscripten::selectionOf(const LauncherRooms_Emscripten& rooms, const LauncherRuns_Emscripten& runs) {
  std::vector<LobbyEntry>       entries     = rooms.entries();
  const std::vector<LobbyEntry> runsEntries = runs.entries();
  entries.insert(entries.end(), runsEntries.begin(), runsEntries.end());
  return LobbySelection(entries);
}

emscripten::val LobbySelection_Emscripten::filters() const {
  return LobbyIconObjects_Emscripten::of(_selection.filters());
}

std::string LobbySelection_Emscripten::filter() const {
  return _selection.filter();
}

void LobbySelection_Emscripten::choose(const std::string& filter) {
  _selection.choose(filter);
}

std::string LobbySelection_Emscripten::text() const {
  return _selection.text();
}

void LobbySelection_Emscripten::search(const std::string& text) {
  _selection.search(text);
}

bool LobbySelection_Emscripten::shows(int card) const {
  return _selection.shows(card);
}

std::string LobbySelection_Emscripten::commandFoundIn(int card) const {
  return _selection.commandFoundIn(card);
}

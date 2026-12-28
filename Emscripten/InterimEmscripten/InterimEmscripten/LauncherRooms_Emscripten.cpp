#include "LauncherRooms_Emscripten.hpp"

#include "BackgroundObject_Emscripten.hpp"
#include "LobbyIconObjects_Emscripten.hpp"
#include "Room.hpp"
#include "room/LobbyIcons.hpp"
#include "room/RoomText.hpp"

#include <string>
#include <vector>

using emscripten::val;


LauncherRooms_Emscripten::LauncherRooms_Emscripten(const val& roomFiles, const val& roomTexts, const val& savedSnapshots) :
  _roomFolder(emscripten::vecFromJSArray<std::string>(roomFiles), emscripten::vecFromJSArray<std::string>(roomTexts)),
  _rooms(&_roomFolder),
  _saved(emscripten::vecFromJSArray<std::string>(savedSnapshots))
{
}

val LauncherRooms_Emscripten::rooms() const {
  val rooms = val::array();
  for (int index = 0; index < _rooms.size(); index++) {
    rooms.call<void>("push", roomOf(index));
  }
  return rooms;
}

val LauncherRooms_Emscripten::roomOf(int index) const {
  const Room& room  = _rooms.room(index);
  val         shown = val::object();
  shown.set("file",          _rooms.file(index));
  shown.set("name",          room.name());
  shown.set("description",   room.description());
  shown.set("altoCount",     room.size());
  shown.set("altos",         RoomText::altos(room));
  shown.set("details",       val::array(RoomText::details(room)));
  shown.set("screenshot",    room.screenshot());
  shown.set("backportLabel", room.backportLabel());
  shown.set("entry",         room.entry());
  shown.set("icons",         LobbyIconObjects_Emscripten::of(LobbyIcons::of(room, readyIn(room))));
  BackgroundObject_Emscripten::addTo(&shown, room.background());
  return shown;
}

std::vector<NamedSnapshot> LauncherRooms_Emscripten::readyIn(const Room& room) const {
  return room.snapshotsIn(SavedResourceFiles::RESTRICTED, &_saved);
}

std::vector<LobbyEntry> LauncherRooms_Emscripten::entries() const {
  std::vector<LobbyEntry> entries;
  for (int index = 0; index < _rooms.size(); index++) {
    entries.push_back(LobbyEntry(_rooms.room(index), readyIn(_rooms.room(index))));
  }
  return entries;
}

val LauncherRooms_Emscripten::problems() const {
  val problems = val::array();
  for (const std::string& problem : _rooms.problems()) {
    problems.call<void>("push", problem);
  }
  return problems;
}

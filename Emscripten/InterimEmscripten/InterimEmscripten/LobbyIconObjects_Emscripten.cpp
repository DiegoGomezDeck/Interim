#include "LobbyIconObjects_Emscripten.hpp"

using emscripten::val;


val LobbyIconObjects_Emscripten::of(const std::vector<LobbyIcon>& icons) {
  val list = val::array();
  for (const LobbyIcon& icon : icons) {
    val object = val::object();
    object.set("name", icon.name());
    object.set("title", icon.title());
    list.call<void>("push", object);
  }
  return list;
}

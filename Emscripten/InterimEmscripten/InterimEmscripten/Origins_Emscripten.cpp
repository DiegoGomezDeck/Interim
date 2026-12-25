#include "Origins_Emscripten.hpp"

#include "credits/Origins.hpp"

using emscripten::val;


static val objectOf(const Origin& origin) {
  val object = val::object();
  object.set("name", origin.name());
  object.set("site", origin.site());
  object.set("account", origin.account());
  object.set("link", origin.link());
  return object;
}

val Origins_Emscripten::origins() {
  val origins = val::object();
  origins.set("introduction", Origins::introduction());
  origins.set("list", listOf(Origins::all()));
  return origins;
}

val Origins_Emscripten::of(const Room& room) {
  return listOf(Origins::of(room));
}

val Origins_Emscripten::listOf(const std::vector<Origin>& origins) {
  val list = val::array();
  for (const Origin& origin : origins) {
    list.call<void>("push", objectOf(origin));
  }
  return list;
}

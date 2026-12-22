#include "Credits_Emscripten.hpp"

#include "credits/Credits.hpp"

#include <vector>

using emscripten::val;


static val objectOf(const Credit& credit) {
  val object = val::object();
  object.set("name", credit.name());
  object.set("contribution", credit.contribution());
  object.set("link", credit.link());
  return object;
}

val Credits_Emscripten::credits() {
  const std::vector<Credit> all  = Credits::all();
  val                       list = val::array();
  for (size_t index = 0; index < all.size(); index++) {
    list.call<void>("push", objectOf(all[index]));
  }
  val credits = val::object();
  credits.set("introduction", Credits::introduction());
  credits.set("list", list);
  return credits;
}

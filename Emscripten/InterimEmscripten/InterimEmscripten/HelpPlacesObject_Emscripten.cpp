#include "HelpPlacesObject_Emscripten.hpp"

#include "RectObject_Emscripten.hpp"

using emscripten::val;


val HelpPlacesObject_Emscripten::of(const std::vector<HelpPlace>& places) {
  val list = val::array();
  for (const HelpPlace& place : places) {
    val object = val::object();
    object.set("section", place.section());
    object.set("label", place.label());
    object.set("button", RectObject_Emscripten::of(place.button()));
    object.set("printsFor", place.printsFor());
    list.call<void>("push", object);
  }
  return list;
}

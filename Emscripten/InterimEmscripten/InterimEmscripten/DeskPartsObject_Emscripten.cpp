#include "DeskPartsObject_Emscripten.hpp"

#include "RectObject_Emscripten.hpp"

using emscripten::val;


val DeskPartsObject_Emscripten::of(const std::vector<DeskPart>& parts) {
  val list = val::array();
  for (const DeskPart& part : parts) {
    val object = val::object();
    object.set("section", part.section());
    object.set("label", part.label());
    object.set("button", RectObject_Emscripten::of(part.button()));
    list.call<void>("push", object);
  }
  return list;
}

#include "AltoDrawingObject_Emscripten.hpp"

#include "RectObject_Emscripten.hpp"

using emscripten::val;


val AltoDrawingObject_Emscripten::shadowOf(const BoxShadow& shadow) {
  val object = val::object();
  object.set("x", shadow.x());
  object.set("y", shadow.y());
  object.set("blur", shadow.blur());
  object.set("opacity", BoxShadow::OPACITY);
  return object;
}

val AltoDrawingObject_Emscripten::of(const std::vector<DrawnBox>& boxes) {
  val list = val::array();
  for (const DrawnBox& box : boxes) {
    val object = val::object();
    object.set("rect", RectObject_Emscripten::of(box.rect()));
    object.set("corner", box.corner());
    object.set("color", box.color());
    object.set("edge", box.edge());
    object.set("shadow", box.isAShadow() ? shadowOf(box.shadow()) : val::null());
    list.call<void>("push", object);
  }
  return list;
}

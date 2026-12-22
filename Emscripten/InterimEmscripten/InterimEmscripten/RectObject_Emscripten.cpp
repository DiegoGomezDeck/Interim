#include "RectObject_Emscripten.hpp"

using emscripten::val;


val RectObject_Emscripten::of(const PageRect& rect) {
  val object = val::object();
  object.set("x", rect.minX());
  object.set("y", rect.minY());
  object.set("width", rect.width());
  object.set("height", rect.height());
  return object;
}

PageRect RectObject_Emscripten::read(const val& object) {
  return PageRect(object["x"].as<double>(), object["y"].as<double>(), object["width"].as<double>(), object["height"].as<double>());
}

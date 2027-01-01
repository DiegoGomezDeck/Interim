#include "DrawnDevicesObject_Emscripten.hpp"

#include "RectObject_Emscripten.hpp"

using emscripten::val;


val DrawnDevicesObject_Emscripten::packOf(const PackLabel& pack) {
  if (!pack.isShown()) {
    return val::null();
  }
  val object = val::object();
  object.set("text", pack.text());
  object.set("place", RectObject_Emscripten::of(pack.place()));
  object.set("letterSize", pack.letterSize());
  return object;
}

val DrawnDevicesObject_Emscripten::of(const std::vector<DrawnDevice>& devices) {
  val list = val::array();
  for (const DrawnDevice& device : devices) {
    val object = val::object();
    object.set("name", device.device().name());
    object.set("frame", RectObject_Emscripten::of(device.frame()));
    object.set("label", RectObject_Emscripten::of(device.name()));
    object.set("nameSize", device.nameSize());
    object.set("pack", packOf(device.pack()));
    list.call<void>("push", object);
  }
  return list;
}

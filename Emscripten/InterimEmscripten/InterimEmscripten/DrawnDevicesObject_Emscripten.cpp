#include "DrawnDevicesObject_Emscripten.hpp"

#include "RectObject_Emscripten.hpp"

using emscripten::val;


val DrawnDevicesObject_Emscripten::of(const std::vector<DrawnDevice>& devices) {
  val list = val::array();
  for (const DrawnDevice& device : devices) {
    val object = val::object();
    object.set("name", device.device().name());
    object.set("frame", RectObject_Emscripten::of(device.frame()));
    object.set("showsName", device.hasName());
    object.set("label", RectObject_Emscripten::of(device.name()));
    object.set("nameSize", device.nameSize());
    object.set("hasNamePlate", device.hasNamePlate());
    list.call<void>("push", object);
  }
  return list;
}

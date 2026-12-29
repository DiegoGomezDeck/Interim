#include "RoomSchematicObject_Emscripten.hpp"

#include "RectObject_Emscripten.hpp"
#include "room/DeviceIcon.hpp"

using emscripten::val;


val RoomSchematicObject_Emscripten::of(const RoomSchematic& schematic) {
  val object = val::object();
  object.set("cable", rects(schematic.cable()));
  object.set("cableName", rects(schematic.cableName()));
  object.set("drops", rects(schematic.drops()));
  object.set("transceivers", rects(schematic.transceivers()));
  object.set("terminators", rects(schematic.terminators()));
  object.set("devices", devices(schematic.devices()));
  return object;
}

val RoomSchematicObject_Emscripten::rects(const std::vector<PageRect>& rects) {
  val list = val::array();
  for (const PageRect& rect : rects) {
    list.call<void>("push", RectObject_Emscripten::of(rect));
  }
  return list;
}

val RoomSchematicObject_Emscripten::devices(const std::vector<PlacedDevice>& devices) {
  val list = val::array();
  for (const PlacedDevice& device : devices) {
    val object = val::object();
    object.set("name", device.device().name());
    object.set("showsName", device.hasName());
    object.set("wire", RectObject_Emscripten::of(device.wire()));
    object.set("icon", RectObject_Emscripten::of(device.icon()));
    object.set("label", RectObject_Emscripten::of(device.name()));
    object.set("lines", icon(device.device().kind()));
    list.call<void>("push", object);
  }
  return list;
}

val RoomSchematicObject_Emscripten::icon(DeviceKind kind) {
  val lines = val::array();
  for (const std::vector<PagePoint>& line : DeviceIcon::of(kind)) {
    val points = val::array();
    for (const PagePoint& point : line) {
      points.call<void>("push", point.x());
      points.call<void>("push", point.y());
    }
    lines.call<void>("push", points);
  }
  return lines;
}

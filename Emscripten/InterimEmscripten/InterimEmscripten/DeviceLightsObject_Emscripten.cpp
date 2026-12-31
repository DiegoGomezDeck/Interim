#include "DeviceLightsObject_Emscripten.hpp"

#include "RectObject_Emscripten.hpp"

using emscripten::val;


val DeviceLightsObject_Emscripten::of(const std::vector<DeviceLight>& lights) {
  val list = val::array();
  for (const DeviceLight& light : lights) {
    val object = val::object();
    object.set("machine", light.machine());
    object.set("light", light.light());
    object.set("lamp", RectObject_Emscripten::of(light.lamp()));
    object.set("waves", light.hasWaves() ? wavesOf(light.waves()) : val::null());
    list.call<void>("push", object);
  }
  return list;
}

val DeviceLightsObject_Emscripten::wavesOf(const SoundWaves& waves) {
  val covers = val::array();
  for (const PageRect& cover : waves.covers()) {
    covers.call<void>("push", RectObject_Emscripten::of(cover));
  }
  val object = val::object();
  object.set("x", waves.centre().x());
  object.set("y", waves.centre().y());
  object.set("nearest", waves.nearest());
  object.set("farthest", waves.farthest());
  object.set("line", SoundWaves::LINE);
  object.set("covers", covers);
  return object;
}

val DeviceLightsObject_Emscripten::of(const AltoLights& lights) {
  val list = val::array();
  for (int light = 0; light < AltoLights::COUNT; light++) {
    val object = val::object();
    object.set("work", static_cast<int>(lights.work(light)));
    object.set("isOn", lights.work(light) != DeviceWork::IDLE);
    object.set("color", lights.color(light));
    object.set("brightness", lights.brightness(light));
    list.call<void>("push", object);
  }
  return list;
}

#include "SpeedBarsObject_Emscripten.hpp"

#include "session/SpeedText.hpp"

using emscripten::val;


val SpeedBarsObject_Emscripten::barOf(const SpeedBars& bars, int bar) {
  val object = val::object();
  object.set("height", bars.heightOf(bar));
  object.set("belowRealTime", bars.isBelowRealTime(bar));
  return object;
}

val SpeedBarsObject_Emscripten::of(const SpeedBars& bars, const Speed& now) {
  val all = val::array();
  for (int bar = 0; bar < bars.size(); bar++) {
    all.call<void>("push", barOf(bars, bar));
  }
  val object = val::object();
  object.set("figure", SpeedText::ratio(now));
  object.set("belowRealTime", now.isBelowRealTime());
  object.set("average", bars.averageHeight());
  object.set("bars", all);
  return object;
}

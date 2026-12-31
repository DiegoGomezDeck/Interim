#include "TypingObject_Emscripten.hpp"

#include "RectObject_Emscripten.hpp"

using emscripten::val;


val TypingObject_Emscripten::of(const std::vector<TypingPlace>& places) {
  val list = val::array();
  for (const TypingPlace& place : places) {
    list.call<void>("push", of(place));
  }
  return list;
}

val TypingObject_Emscripten::of(const TypingPlace& place) {
  val object = val::object();
  object.set("machine", place.machine());
  object.set("opening", RectObject_Emscripten::of(place.opening()));
  object.set("sheet", RectObject_Emscripten::of(place.sheet()));
  object.set("inked", RectObject_Emscripten::of(place.inked()));
  object.set("slot", RectObject_Emscripten::of(place.slot()));
  object.set("carriage", RectObject_Emscripten::of(place.carriage()));
  object.set("travel", place.travel());
  return object;
}

val TypingObject_Emscripten::of(const HyTypeWork& work) {
  val strikes = val::array();
  for (const HyTypeStrike& strike : work.strikes()) {
    val object = val::object();
    object.set("across", strike.across());
    object.set("down", strike.down());
    strikes.call<void>("push", object);
  }
  val object = val::object();
  object.set("hasNewSheet", work.hasNewSheet());
  object.set("across", work.across());
  object.set("down", work.down());
  object.set("strikes", strikes);
  return object;
}

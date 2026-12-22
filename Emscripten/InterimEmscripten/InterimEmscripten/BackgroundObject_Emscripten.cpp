#include "BackgroundObject_Emscripten.hpp"

#include "BackgroundColor.hpp"

using emscripten::val;


void BackgroundObject_Emscripten::addTo(val* object, const Background& background) {
  object->set("backgroundColor", background.color());
  object->set("hasBackgroundColor", background.hasColor());
  object->set("onLightBackground", BackgroundColor(background.color()).isLight());
  object->set("backgroundImage", background.image());
  object->set("backgroundFit", background.fit());
  object->set("backgroundCredit", background.credit());
}

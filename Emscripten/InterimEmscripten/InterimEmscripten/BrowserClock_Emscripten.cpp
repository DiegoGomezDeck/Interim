#include "BrowserClock_Emscripten.hpp"

#include <emscripten/emscripten.h>


double BrowserClock_Emscripten::nowMillis() {
  return emscripten_get_now();
}

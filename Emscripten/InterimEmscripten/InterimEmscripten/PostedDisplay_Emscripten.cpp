#include "PostedDisplay_Emscripten.hpp"

#include <emscripten/val.h>

using emscripten::typed_memory_view;
using emscripten::val;


PostedDisplay_Emscripten::PostedDisplay_Emscripten(int machine, const AltoScreen* screen) :
  _machine(machine),
  _screen(screen),
  _rgba(screen)
{
}

void PostedDisplay_Emscripten::show() {
  val buffer = val::module_property("takeAltoFrameBuffer")(_machine, _rgba.byteCount());
  if (buffer.isNull()) {
    return;
  }
  _rgba.paint();
  val::global("Uint8Array").new_(buffer).call<void>("set", typed_memory_view((size_t) _rgba.byteCount(), _rgba.bytes()));
  val::module_property("onAltoFrame")(_machine, buffer, _screen->width(), _screen->height());
}

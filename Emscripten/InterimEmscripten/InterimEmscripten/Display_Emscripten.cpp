#include "Display_Emscripten.hpp"

using emscripten::typed_memory_view;
using emscripten::val;


Display_Emscripten::Display_Emscripten(const std::string& canvasID, const AltoScreen* screen) :
  _canvas(val::global("document").call<val>("getElementById", canvasID)),
  _context(val::null()),
  _imageData(val::null()),
  _rgba(screen)
{
  _canvas.set("width", screen->width());
  _canvas.set("height", screen->height());
  _context   = _canvas.call<val>("getContext", std::string("2d"));
  _imageData = _context.call<val>("createImageData", screen->width(), screen->height());
}

void Display_Emscripten::show() {
  _rgba.paint();
  _imageData["data"].call<void>("set", typed_memory_view((size_t) _rgba.byteCount(), _rgba.bytes()));
  _context.call<void>("putImageData", _imageData, 0, 0);
}

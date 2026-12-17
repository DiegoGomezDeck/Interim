#ifndef Display_Emscripten_hpp
#define Display_Emscripten_hpp

#include "AltoScreen.hpp"
#include "ScreenRGBA.hpp"

#include <emscripten/val.h>

#include <string>


class Display_Emscripten {
private:
  emscripten::val _canvas;
  emscripten::val _context;
  emscripten::val _imageData;
  ScreenRGBA      _rgba;

public:
  Display_Emscripten(const std::string& canvasID, const AltoScreen* screen);

  void show();

};


#endif

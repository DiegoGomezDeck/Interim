#ifndef PostedDisplay_Emscripten_hpp
#define PostedDisplay_Emscripten_hpp

#include "screen/AltoScreen.hpp"
#include "screen/ScreenRGBA.hpp"


class PostedDisplay_Emscripten {
private:
  const int         _machine;
  const AltoScreen* _screen;
  ScreenRGBA        _rgba;

public:
  PostedDisplay_Emscripten(int machine, const AltoScreen* screen);

  void show();

};


#endif

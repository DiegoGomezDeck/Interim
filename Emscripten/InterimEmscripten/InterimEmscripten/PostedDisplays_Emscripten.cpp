#include "PostedDisplays_Emscripten.hpp"

#include "PostedDisplay_Emscripten.hpp"


std::unique_ptr<MachineDisplay> PostedDisplays_Emscripten::displayOf(int machine, const AltoScreen* screen) const {
  return std::make_unique<PostedDisplay_Emscripten>(machine, screen);
}

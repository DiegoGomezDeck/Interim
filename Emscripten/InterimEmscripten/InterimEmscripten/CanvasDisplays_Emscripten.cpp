#include "CanvasDisplays_Emscripten.hpp"

#include "Display_Emscripten.hpp"


CanvasDisplays_Emscripten::CanvasDisplays_Emscripten(const std::vector<std::string>& canvasIDs) :
  _canvasIDs(canvasIDs)
{
}

std::unique_ptr<MachineDisplay> CanvasDisplays_Emscripten::displayOf(int machine, const AltoScreen* screen) const {
  return std::make_unique<Display_Emscripten>(_canvasIDs.at((size_t) machine), screen);
}

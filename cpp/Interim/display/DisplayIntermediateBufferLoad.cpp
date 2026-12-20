#include "DisplayIntermediateBufferLoad.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayIntermediateBufferLoad::DisplayIntermediateBufferLoad() :
  _controller(NULL)
{
}

void DisplayIntermediateBufferLoad::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayIntermediateBufferLoad::fire(long long skew) {
  _controller->loadIntermediateBuffer();
}

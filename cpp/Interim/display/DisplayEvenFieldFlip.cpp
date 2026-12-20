#include "DisplayEvenFieldFlip.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayEvenFieldFlip::DisplayEvenFieldFlip() :
  _controller(NULL)
{
}

void DisplayEvenFieldFlip::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayEvenFieldFlip::fire(long long skew) {
  _controller->flipEvenField();
}

#include "DisplayHorizontalBlank.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayHorizontalBlank::DisplayHorizontalBlank() :
  _controller(NULL)
{
}

void DisplayHorizontalBlank::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayHorizontalBlank::fire(long long skew) {
  _controller->horizontalBlankEnd(skew);
}

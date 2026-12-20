#include "DisplayVerticalBlankEnd.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayVerticalBlankEnd::DisplayVerticalBlankEnd() :
  _controller(NULL)
{
}

void DisplayVerticalBlankEnd::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayVerticalBlankEnd::fire(long long skew) {
  _controller->verticalBlankEnd();
}

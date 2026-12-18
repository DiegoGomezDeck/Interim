#include "DisplayVerticalSync.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayVerticalSync::DisplayVerticalSync() :
  _controller(NULL)
{
}

void DisplayVerticalSync::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayVerticalSync::fire(long long skew) {
  _controller->verticalSync();
}

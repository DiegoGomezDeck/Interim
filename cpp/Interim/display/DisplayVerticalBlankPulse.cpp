#include "DisplayVerticalBlankPulse.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayVerticalBlankPulse::DisplayVerticalBlankPulse() :
  _controller(NULL)
{
}

void DisplayVerticalBlankPulse::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayVerticalBlankPulse::fire(long long skew) {
  _controller->verticalBlankPulse();
}

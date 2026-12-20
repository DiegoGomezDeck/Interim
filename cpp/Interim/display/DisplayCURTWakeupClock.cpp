#include "DisplayCURTWakeupClock.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayCURTWakeupClock::DisplayCURTWakeupClock() :
  _controller(NULL)
{
}

void DisplayCURTWakeupClock::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayCURTWakeupClock::fire(long long skew) {
  _controller->clockCURTWakeup();
}

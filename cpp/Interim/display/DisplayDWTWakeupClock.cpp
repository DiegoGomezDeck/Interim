#include "DisplayDWTWakeupClock.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayDWTWakeupClock::DisplayDWTWakeupClock() :
  _controller(NULL)
{
}

void DisplayDWTWakeupClock::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayDWTWakeupClock::fire(long long skew) {
  _controller->clockDWTWakeup();
}

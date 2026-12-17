#include "DisplayWordTime.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayWordTime::DisplayWordTime() :
  _controller(NULL)
{
}

void DisplayWordTime::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayWordTime::fire(long long skew) {
  _controller->wordTime(skew);
}

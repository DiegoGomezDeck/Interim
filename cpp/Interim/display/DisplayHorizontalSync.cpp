#include "DisplayHorizontalSync.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayHorizontalSync::DisplayHorizontalSync() :
  _controller(NULL)
{
}

void DisplayHorizontalSync::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayHorizontalSync::fire(long long skew) {
  _controller->horizontalSyncEnd();
}

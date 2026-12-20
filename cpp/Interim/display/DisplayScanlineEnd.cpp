#include "DisplayScanlineEnd.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayScanlineEnd::DisplayScanlineEnd() :
  _controller(NULL)
{
}

void DisplayScanlineEnd::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayScanlineEnd::fire(long long skew) {
  _controller->scanlineEnd(skew);
}

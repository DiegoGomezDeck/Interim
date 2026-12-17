#include "DisplayVerticalBlankScanline.hpp"

#include "display/DisplayController.hpp"

#include <stddef.h>


DisplayVerticalBlankScanline::DisplayVerticalBlankScanline() :
  _controller(NULL)
{
}

void DisplayVerticalBlankScanline::connect(DisplayController* controller) {
  _controller = controller;
}

void DisplayVerticalBlankScanline::fire(long long skew) {
  _controller->verticalBlankScanline(skew);
}

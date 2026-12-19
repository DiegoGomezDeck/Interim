#include "DiskStrobon.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskStrobon::DiskStrobon() :
  _controller(NULL)
{
}

void DiskStrobon::connect(DiskController* controller) {
  _controller = controller;
}

void DiskStrobon::fire(long long skew) {
  _controller->endStrobe();
}

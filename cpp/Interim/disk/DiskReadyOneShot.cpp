#include "DiskReadyOneShot.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskReadyOneShot::DiskReadyOneShot() :
  _controller(NULL)
{
}

void DiskReadyOneShot::connect(DiskController* controller) {
  _controller = controller;
}

void DiskReadyOneShot::fire(long long skew) {
  _controller->endReadyOneShot();
}

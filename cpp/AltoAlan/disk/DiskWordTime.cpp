#include "DiskWordTime.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskWordTime::DiskWordTime() :
  _controller(NULL)
{
}

void DiskWordTime::connect(DiskController* controller) {
  _controller = controller;
}

void DiskWordTime::fire(long long skew) {
  _controller->wordTime(skew);
}

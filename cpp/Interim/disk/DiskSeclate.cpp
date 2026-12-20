#include "DiskSeclate.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskSeclate::DiskSeclate() :
  _controller(NULL)
{
}

void DiskSeclate::connect(DiskController* controller) {
  _controller = controller;
}

void DiskSeclate::fire(long long skew) {
  _controller->seclate(skew);
}

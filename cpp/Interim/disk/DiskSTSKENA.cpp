#include "DiskSTSKENA.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskSTSKENA::DiskSTSKENA() :
  _controller(NULL)
{
}

void DiskSTSKENA::connect(DiskController* controller) {
  _controller = controller;
}

void DiskSTSKENA::fire(long long skew) {
  _controller->clockSTSKENA();
}

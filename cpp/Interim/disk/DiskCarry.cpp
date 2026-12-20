#include "DiskCarry.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskCarry::DiskCarry() :
  _controller(NULL)
{
}

void DiskCarry::connect(DiskController* controller) {
  _controller = controller;
}

void DiskCarry::fire(long long skew) {
  _controller->carry();
}

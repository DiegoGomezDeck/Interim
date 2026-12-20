#include "DiskWAKEKWDT.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskWAKEKWDT::DiskWAKEKWDT() :
  _controller(NULL)
{
}

void DiskWAKEKWDT::connect(DiskController* controller) {
  _controller = controller;
}

void DiskWAKEKWDT::fire(long long skew) {
  _controller->clockWAKEKWDT();
}

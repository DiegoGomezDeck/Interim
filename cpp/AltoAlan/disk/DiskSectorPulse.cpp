#include "DiskSectorPulse.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskSectorPulse::DiskSectorPulse() :
  _controller(NULL)
{
}

void DiskSectorPulse::connect(DiskController* controller) {
  _controller = controller;
}

void DiskSectorPulse::fire(long long skew) {
  _controller->sectorPulse(skew);
}

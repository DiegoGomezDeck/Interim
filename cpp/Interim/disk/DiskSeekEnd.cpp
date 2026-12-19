#include "DiskSeekEnd.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskSeekEnd::DiskSeekEnd() :
  _controller(NULL),
  _unit(DiskUnit::DP0)
{
}

void DiskSeekEnd::connect(DiskController* controller, DiskUnit unit) {
  _controller = controller;
  _unit       = unit;
}

void DiskSeekEnd::fire(long long skew) {
  _controller->endSeek(_unit);
}

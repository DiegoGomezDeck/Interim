#include "DiskSeekStep.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskSeekStep::DiskSeekStep() :
  _controller(NULL)
{
}

void DiskSeekStep::connect(DiskController* controller) {
  _controller = controller;
}

void DiskSeekStep::fire(long long skew) {
  _controller->seekStep(skew);
}

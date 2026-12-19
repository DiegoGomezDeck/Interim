#include "DiskSeekEnd.hpp"

#include "disk/DiskController.hpp"

#include <stddef.h>


DiskSeekEnd::DiskSeekEnd() :
  _controller(NULL)
{
}

void DiskSeekEnd::connect(DiskController* controller) {
  _controller = controller;
}

void DiskSeekEnd::fire(long long skew) {
  _controller->endSeek();
}

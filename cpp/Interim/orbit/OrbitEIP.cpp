#include "OrbitEIP.hpp"

#include "orbit/OrbitController.hpp"

#include <stddef.h>


OrbitEIP::OrbitEIP() :
  _controller(NULL)
{
}

void OrbitEIP::connect(OrbitController* controller) {
  _controller = controller;
}

bool OrbitEIP::slotTake() const {
  return _controller->slotTake();
}

int OrbitEIP::fa() const {
  return _controller->fa();
}

unsigned short OrbitEIP::outputData() {
  return _controller->outputData();
}

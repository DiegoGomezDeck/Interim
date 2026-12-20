#include "EthernetWordTransmission.hpp"

#include "ethernet/EthernetController.hpp"

#include <stddef.h>


EthernetWordTransmission::EthernetWordTransmission() :
  _controller(NULL)
{
}

void EthernetWordTransmission::connect(EthernetController* controller) {
  _controller = controller;
}

void EthernetWordTransmission::fire(long long skew) {
  _controller->transmitWord();
}

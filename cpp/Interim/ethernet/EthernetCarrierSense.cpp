#include "EthernetCarrierSense.hpp"

#include "ethernet/EthernetController.hpp"

#include <stddef.h>


EthernetCarrierSense::EthernetCarrierSense() :
  _controller(NULL)
{
}

void EthernetCarrierSense::connect(EthernetController* controller) {
  _controller = controller;
}

void EthernetCarrierSense::fire(long long skew) {
  _controller->senseCarrier();
}

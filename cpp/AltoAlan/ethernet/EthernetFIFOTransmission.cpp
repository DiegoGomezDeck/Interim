#include "EthernetFIFOTransmission.hpp"

#include "ethernet/EthernetController.hpp"

#include <stddef.h>


EthernetFIFOTransmission::EthernetFIFOTransmission() :
  _controller(NULL)
{
}

void EthernetFIFOTransmission::connect(EthernetController* controller) {
  _controller = controller;
}

void EthernetFIFOTransmission::fire(long long skew) {
  _controller->fifoTransmitted();
}

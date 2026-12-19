#include "EthernetCountdownWakeup.hpp"

#include "ethernet/EthernetController.hpp"

#include <stddef.h>


EthernetCountdownWakeup::EthernetCountdownWakeup() :
  _controller(NULL)
{
}

void EthernetCountdownWakeup::connect(EthernetController* controller) {
  _controller = controller;
}

void EthernetCountdownWakeup::mrtWakeup() {
  _controller->mrtWakeup();
}

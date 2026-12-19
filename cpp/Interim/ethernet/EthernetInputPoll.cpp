#include "EthernetInputPoll.hpp"

#include "ethernet/EthernetController.hpp"

#include <stddef.h>


EthernetInputPoll::EthernetInputPoll() :
  _controller(NULL)
{
}

void EthernetInputPoll::connect(EthernetController* controller) {
  _controller = controller;
}

void EthernetInputPoll::fire(long long skew) {
  _controller->pollInput(skew);
}

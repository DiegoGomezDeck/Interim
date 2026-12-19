#include "NoEthernetInterface.hpp"

#include "cpu/Bus.hpp"


unsigned short NoEthernetInterface::rsnf() const {
  return Bus::UNDRIVEN;
}

void NoEthernetInterface::startf(unsigned short bus) {
}

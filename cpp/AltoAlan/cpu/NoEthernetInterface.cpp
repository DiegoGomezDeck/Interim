#include "NoEthernetInterface.hpp"


unsigned short NoEthernetInterface::rsnf() const {
  return UNDRIVEN_BUS;
}

void NoEthernetInterface::startf(unsigned short bus) {
}

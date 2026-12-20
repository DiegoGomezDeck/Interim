#include "NoROSAdapter.hpp"


void NoROSAdapter::command(unsigned short word) {
}

int NoROSAdapter::statusNibble(int address) const {
  return NO_STATUS;
}

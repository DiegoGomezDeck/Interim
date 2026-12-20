#include "NoEIP.hpp"


bool NoEIP::slotTake() const {
  return false;
}

int NoEIP::fa() const {
  return 0;
}

unsigned short NoEIP::outputData() {
  return 0;
}

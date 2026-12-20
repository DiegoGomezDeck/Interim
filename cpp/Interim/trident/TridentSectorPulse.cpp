#include "TridentSectorPulse.hpp"

#include "trident/TridentController.hpp"

#include <stddef.h>


TridentSectorPulse::TridentSectorPulse() :
  _controller(NULL)
{
}

void TridentSectorPulse::connect(TridentController* controller) {
  _controller = controller;
}

void TridentSectorPulse::fire(long long skew) {
  _controller->sectorPulse(skew);
}

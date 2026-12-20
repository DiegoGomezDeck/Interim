#include "TridentOutputWordTime.hpp"

#include "trident/TridentController.hpp"

#include <stddef.h>


TridentOutputWordTime::TridentOutputWordTime() :
  _controller(NULL)
{
}

void TridentOutputWordTime::connect(TridentController* controller) {
  _controller = controller;
}

void TridentOutputWordTime::fire(long long skew) {
  _controller->outputWordTime(skew);
}

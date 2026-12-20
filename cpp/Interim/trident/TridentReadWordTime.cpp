#include "TridentReadWordTime.hpp"

#include "trident/TridentController.hpp"

#include <stddef.h>


TridentReadWordTime::TridentReadWordTime() :
  _controller(NULL)
{
}

void TridentReadWordTime::connect(TridentController* controller) {
  _controller = controller;
}

void TridentReadWordTime::fire(long long skew) {
  _controller->readWordTime(skew);
}

#include "OrbitRefreshTimer.hpp"

#include "orbit/OrbitController.hpp"

#include <stddef.h>


OrbitRefreshTimer::OrbitRefreshTimer() :
  _controller(NULL)
{
}

void OrbitRefreshTimer::connect(OrbitController* controller) {
  _controller = controller;
}

void OrbitRefreshTimer::fire(long long skew) {
  _controller->refreshTimer(skew);
}

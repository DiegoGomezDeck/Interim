#include "SettledScreen.hpp"


SettledScreen::SettledScreen() :
  _sampled(false),
  _frame(0),
  _firstCycle(0)
{
}

void SettledScreen::sample(int cycle, unsigned int frame) {
  if (!_sampled || frame != _frame) {
    _sampled    = true;
    _frame      = frame;
    _firstCycle = cycle;
  }
}

unsigned int SettledScreen::frame() const {
  return _frame;
}

int SettledScreen::settledCycles(int cycle) const {
  return _sampled ? cycle - _firstCycle : 0;
}

#include "SettledScreen.hpp"


SettledScreen::SettledScreen(int window, int majority) :
  _window(window),
  _majority(majority),
  _sampled(0)
{
  for (int sample = 0; sample < CAPACITY; sample++) {
    _frames[sample] = 0;
  }
}

int SettledScreen::samplesShowing(unsigned int frame) const {
  int samples = 0;
  for (int sample = 0; sample < _window; sample++) {
    samples += _frames[sample] == frame ? 1 : 0;
  }
  return samples;
}

void SettledScreen::sample(unsigned int frame) {
  _frames[_sampled % _window] = frame;
  _sampled++;
}

unsigned int SettledScreen::frame() const {
  unsigned int mostShown = _frames[0];
  for (int sample = 1; sample < _window; sample++) {
    if (samplesShowing(_frames[sample]) > samplesShowing(mostShown)) {
      mostShown = _frames[sample];
    }
  }
  return mostShown;
}

bool SettledScreen::hasSettled() const {
  return _sampled >= _window && samplesShowing(frame()) >= _majority;
}

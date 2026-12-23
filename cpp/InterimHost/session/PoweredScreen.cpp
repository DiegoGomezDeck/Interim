#include "PoweredScreen.hpp"


PoweredScreen::PoweredScreen(const AltoScreen* screen) :
  _screen(screen)
{
}

void PoweredScreen::show(const AltoScreen* screen) {
  _screen = screen;
}

int PoweredScreen::width() const {
  return _screen->width();
}

int PoweredScreen::height() const {
  return _screen->height();
}

int PoweredScreen::scanlineWords() const {
  return _screen->scanlineWords();
}

unsigned short PoweredScreen::word(int scanline, int word) const {
  return _screen->word(scanline, word);
}

#include "AltoFrames.hpp"


AltoFrames::AltoFrames(const PageRect& body, const PageRect& monitor, const PageRect& base, const PageRect& side, const PageRect& screen) :
  _body(body),
  _monitor(monitor),
  _base(base),
  _side(side),
  _screen(screen)
{
}

AltoFrames AltoFrames::ofTheScreen(const PageRect& screen) {
  return AltoFrames(screen, screen, screen, screen, screen);
}

const PageRect& AltoFrames::body() const {
  return _body;
}

const PageRect& AltoFrames::monitor() const {
  return _monitor;
}

const PageRect& AltoFrames::base() const {
  return _base;
}

const PageRect& AltoFrames::side() const {
  return _side;
}

const PageRect& AltoFrames::screen() const {
  return _screen;
}

bool AltoFrames::operator==(const AltoFrames& other) const {
  return _body == other._body && _screen == other._screen;
}

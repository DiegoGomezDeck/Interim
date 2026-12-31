#include "HelpPlace.hpp"

#include "panels/FingerPlace.hpp"
#include "room/AltoDrawing.hpp"

#include <algorithm>


HelpPlace::HelpPlace(const std::string& section, const PageRect& button) :
  _section(section),
  _button(button)
{
}

HelpPlace HelpPlace::keyboardIn(const PageRect& body) {
  return HelpPlace("keyboard", AltoDrawing::keyboardIn(body));
}

HelpPlace HelpPlace::mouseIn(const PageRect& body) {
  return HelpPlace("mouse", fingerWidthAround(AltoDrawing::mouseIn(body), body));
}

PageRect HelpPlace::fingerWidthAround(const PageRect& drawn, const PageRect& body) {
  const PageRect finger = FingerPlace::around(drawn);
  const double   left   = std::max(body.minX(), finger.minX());
  const double   top    = std::max(body.minY(), finger.minY());
  return PageRect(left, top, std::min(body.maxX(), finger.maxX()) - left, std::min(body.maxY(), finger.maxY()) - top);
}

const std::string& HelpPlace::section() const {
  return _section;
}

std::string HelpPlace::label() const {
  return "How to use the " + _section;
}

const PageRect& HelpPlace::button() const {
  return _button;
}

bool HelpPlace::operator==(const HelpPlace& other) const {
  return _section == other._section && _button == other._button;
}

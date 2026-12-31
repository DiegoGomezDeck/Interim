#include "DeskPart.hpp"

#include "panels/FingerPlace.hpp"
#include "room/AltoDrawing.hpp"

#include <algorithm>


DeskPart::DeskPart(const std::string& section, const PageRect& button) :
  _section(section),
  _button(button)
{
}

DeskPart DeskPart::keyboardIn(const PageRect& body) {
  return DeskPart("keyboard", AltoDrawing::keyboardIn(body));
}

DeskPart DeskPart::mouseIn(const PageRect& body) {
  return DeskPart("mouse", fingerWidthAround(AltoDrawing::mouseIn(body), body));
}

PageRect DeskPart::fingerWidthAround(const PageRect& drawn, const PageRect& body) {
  const PageRect finger = FingerPlace::around(drawn);
  const double   left   = std::max(body.minX(), finger.minX());
  const double   top    = std::max(body.minY(), finger.minY());
  return PageRect(left, top, std::min(body.maxX(), finger.maxX()) - left, std::min(body.maxY(), finger.maxY()) - top);
}

const std::string& DeskPart::section() const {
  return _section;
}

std::string DeskPart::label() const {
  return "How to use the " + _section;
}

const PageRect& DeskPart::button() const {
  return _button;
}

bool DeskPart::operator==(const DeskPart& other) const {
  return _section == other._section && _button == other._button;
}

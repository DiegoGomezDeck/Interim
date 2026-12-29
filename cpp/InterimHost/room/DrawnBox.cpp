#include "DrawnBox.hpp"


static const int BLACK = 0x000000;

DrawnBox::DrawnBox(const PageRect& rect, double corner, int color, double edge) :
  DrawnBox(rect, corner, color, edge, BoxShadow::none())
{
}

DrawnBox::DrawnBox(const PageRect& rect, double corner, int color, double edge, const BoxShadow& shadow) :
  _rect(rect),
  _corner(corner),
  _color(color),
  _edge(edge),
  _shadow(shadow)
{
}

DrawnBox DrawnBox::shadowOf(const PageRect& rect, double corner, const BoxShadow& shadow) {
  return DrawnBox(rect, corner, BLACK, 0, shadow);
}

DrawnBox DrawnBox::placedIn(const PageRect& rect, double scale) const {
  return DrawnBox(rect, _corner * scale, _color, _edge, _shadow.scaledBy(scale));
}

const PageRect& DrawnBox::rect() const {
  return _rect;
}

double DrawnBox::corner() const {
  return _corner;
}

int DrawnBox::color() const {
  return _color;
}

double DrawnBox::edge() const {
  return _edge;
}

bool DrawnBox::isAShadow() const {
  return !_shadow.isNone();
}

const BoxShadow& DrawnBox::shadow() const {
  return _shadow;
}

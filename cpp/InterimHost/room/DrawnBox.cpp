#include "DrawnBox.hpp"


DrawnBox::DrawnBox(const PageRect& rect, double corner, int color, double edge) :
  _rect(rect),
  _corner(corner),
  _color(color),
  _edge(edge)
{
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

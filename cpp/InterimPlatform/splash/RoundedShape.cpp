#include "RoundedShape.hpp"

#include <algorithm>
#include <cmath>


static const double REACH_OF_A_BLUR = 3;
static const int    SLICES          = 16;
static const double PI              = 3.14159265358979323846;

RoundedShape::RoundedShape(const PageRect& rect, double corner) :
  _rect(rect),
  _corner(std::max(0.0, corner))
{
}

const PageRect& RoundedShape::rect() const {
  return _rect;
}

RoundedShape RoundedShape::insetBy(double edge) const {
  return RoundedShape(PageRect(_rect.minX() + edge, _rect.minY() + edge, _rect.width() - 2 * edge, _rect.height() - 2 * edge), _corner - edge);
}

double RoundedShape::sideAt(double y) const {
  const double into = std::max({ 0.0, _rect.minY() + _corner - y, y - _rect.maxY() + _corner });
  return _corner - std::sqrt(std::max(0.0, _corner * _corner - into * into));
}

bool RoundedShape::isInARoundedCorner(int x, int y) const {
  return (x < _rect.minX() + _corner || x + 1 > _rect.maxX() - _corner) && (y < _rect.minY() + _corner || y + 1 > _rect.maxY() - _corner);
}

double RoundedShape::overlap(double from, double to, int pixel) {
  return std::max(0.0, std::min(to, pixel + 1.0) - std::max(from, (double) pixel));
}

double RoundedShape::coverageOf(int x, int y) const {
  if (!isInARoundedCorner(x, y)) {
    return overlap(_rect.minX(), _rect.maxX(), x) * overlap(_rect.minY(), _rect.maxY(), y);
  }
  double covered = 0;
  for (int sample = 0; sample < SAMPLES; sample++) {
    const double row = y + (sample + 0.5) / SAMPLES;
    if (row >= _rect.minY() && row <= _rect.maxY()) {
      covered += overlap(_rect.minX() + sideAt(row), _rect.maxX() - sideAt(row), x) / SAMPLES;
    }
  }
  return covered;
}

PageRect RoundedShape::reachedBlurred(double blur) const {
  return insetBy(-REACH_OF_A_BLUR * blur).rect();
}

double RoundedShape::blurredAt(int x, int y, double blur) const {
  const double column = x + 0.5;
  const double row    = y + 0.5;
  const double reach  = REACH_OF_A_BLUR * blur;
  const double deep   = reach + _corner;
  if (column > _rect.minX() + deep && column < _rect.maxX() - deep && row > _rect.minY() + deep && row < _rect.maxY() - deep) {
    return 1;
  }
  const double from  = std::max(_rect.minY(), row - reach);
  const double slice = (std::min(_rect.maxY(), row + reach) - from) / SLICES;
  double       dark  = 0;
  for (int index = 0; index < SLICES && slice > 0; index++) {
    const double at   = from + (index + 0.5) * slice;
    const double side = sideAt(at);
    const double away = (at - row) / blur;
    const double wide = (std::erf((column - _rect.minX() - side) / (blur * std::sqrt(2))) - std::erf((column - _rect.maxX() + side) / (blur * std::sqrt(2)))) / 2;
    dark += std::exp(-away * away / 2) / (blur * std::sqrt(2 * PI)) * slice * wide;
  }
  return std::min(1.0, dark);
}

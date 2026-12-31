#include "PixelArt.hpp"

#include "room/DrawingColors.hpp"

#include <algorithm>
#include <stdexcept>


PixelArt::PixelArt(const std::vector<std::string>& rows) :
  _rows(rows)
{
}

int PixelArt::colorOf(char dot) {
  switch (dot) {
    case '#':
      return DrawingColors::INK;
    case 'w':
      return DrawingColors::WHITE;
    case 'c':
      return DrawingColors::CREAM;
    case 'd':
      return DrawingColors::CHARCOAL;
    case 'g':
      return DESKTOP;
  }
  throw std::invalid_argument(std::string("no color for the dot ") + dot);
}

std::vector<DrawnBox> PixelArt::boxesAt(const PagePoint& corner, double dot) const {
  std::vector<DrawnBox> boxes;
  for (size_t row = 0; row < _rows.size(); row++) {
    const std::string& dots  = _rows[row];
    size_t             first = dots.find_first_not_of(BLANK);
    while (first != std::string::npos) {
      const size_t after = std::min(dots.find_first_not_of(dots[first], first), dots.size());
      boxes.push_back(DrawnBox(PageRect(corner.x() + (double) first * dot, corner.y() + (double) row * dot, (double) (after - first) * dot, dot), 0, colorOf(dots[first]), 0));
      first = dots.find_first_not_of(BLANK, after);
    }
  }
  return boxes;
}

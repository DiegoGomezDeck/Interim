#include "SmalltalkScreen.hpp"

#include "room/DrawingColors.hpp"
#include "splash/PixelArt.hpp"


static const double   EDGE_OF_THE_SCREEN = 1.5;
static const PixelArt CURSOR({
  "#       ",
  "##      ",
  "###     ",
  "####    ",
  "#####   ",
  "######  ",
  "####### ",
  "####    ",
  "## ##   ",
  "#  ##   ",
  "    ##  ",
  "    ##  ",
  "     ## ",
  "     ## ",
  "      ##",
  "      ##"
});

SmalltalkScreen::SmalltalkScreen(const PageRect& screen, double columns) :
  _corner(screen.minX(), screen.minY()),
  _cell(screen.width() / columns),
  _boxes({ DrawnBox(screen, 0, PixelArt::DESKTOP, EDGE_OF_THE_SCREEN) })
{
}

void SmalltalkScreen::addWindow(const PageRect& window) {
  _boxes.push_back(DrawnBox(PageRect(_corner.x() + (window.minX() - 0.5) * _cell, _corner.y() + (window.minY() - 0.5) * _cell, (window.width() + 1) * _cell, (window.height() + 1) * _cell), 0, DrawingColors::WHITE, _cell));
}

void SmalltalkScreen::addLine(double x, double y, double width, double height) {
  _boxes.push_back(DrawnBox(PageRect(_corner.x() + x * _cell, _corner.y() + y * _cell, width * _cell, height * _cell), 0, DrawingColors::INK, 0));
}

void SmalltalkScreen::addCursor(double x, double y, double dot) {
  const std::vector<DrawnBox> cursor = CURSOR.boxesAt(PagePoint(_corner.x() + x * _cell, _corner.y() + y * _cell), dot * _cell);
  _boxes.insert(_boxes.end(), cursor.begin(), cursor.end());
}

const std::vector<DrawnBox>& SmalltalkScreen::boxes() const {
  return _boxes;
}

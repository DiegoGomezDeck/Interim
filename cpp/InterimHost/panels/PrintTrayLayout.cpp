#include "PrintTrayLayout.hpp"


PrintTrayLayout::PrintTrayLayout(double width) :
  _width(width)
{
}

double PrintTrayLayout::shareTop() {
  return MARGIN + SHEET + GAP;
}

double PrintTrayLayout::height() {
  return shareTop() + BUTTON + MARGIN;
}

PageRect PrintTrayLayout::sheetsFrame() const {
  return PageRect(SIDE, MARGIN, _width - SIDE, SHEET);
}

PageRect PrintTrayLayout::sheetFrame(int sheet, double widthPerHeight) const {
  const double width = SHEET * widthPerHeight;
  return PageRect(sheet * (width + GAP), 0, width, SHEET);
}

PageRect PrintTrayLayout::shareFrame(double buttonWidth) const {
  return PageRect(SIDE, shareTop(), buttonWidth, BUTTON);
}

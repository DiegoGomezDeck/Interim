#ifndef ArrangementPages_hpp
#define ArrangementPages_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/AltoPage.hpp"

#include <cmath>


static const PageSize ALTO(606, 808);
static const AltoPage IPAD_LANDSCAPE(PageRect(0, 0, 1194, 834), ALTO, 2);
static const AltoPage IPAD_PORTRAIT(PageRect(0, 0, 834, 1194), ALTO, 2);
static const AltoPage IPAD_MINI_PORTRAIT(PageRect(0, 0, 744, 1133), ALTO, 2);
static const AltoPage WEB_RETINA(PageRect(0, 0, 1060, 900), ALTO, 2);
static const AltoPage IPHONE_LANDSCAPE(PageRect(59, 0, 734, 372), ALTO, 3);
static const AltoPage IPHONE_PORTRAIT(PageRect(0, 59, 393, 759), ALTO, 3);

inline bool isAt(const PageRect& frame, double x, double y, double width, double height) {
  const double pixel = 0.51;
  return std::abs(frame.minX() - x) < pixel && std::abs(frame.minY() - y) < pixel && std::abs(frame.width() - width) < 0.01 && std::abs(frame.height() - height) < 0.01;
}


#endif

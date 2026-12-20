#ifndef GeometryPrinting_hpp
#define GeometryPrinting_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"

#include <ostream>


inline std::ostream& operator<<(std::ostream& stream, const PagePoint& point) {
  return stream << "(" << point.x() << ", " << point.y() << ")";
}

inline std::ostream& operator<<(std::ostream& stream, const PageRect& rect) {
  return stream << "(" << rect.minX() << ", " << rect.minY() << ", " << rect.width() << ", " << rect.height() << ")";
}


#endif

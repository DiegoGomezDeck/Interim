#ifndef PageGeometry_hpp
#define PageGeometry_hpp

#import <CoreGraphics/CoreGraphics.h>

#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class PageGeometry {
public:
  static PageRect rectOf(CGRect rect) {
    return PageRect(rect.origin.x, rect.origin.y, rect.size.width, rect.size.height);
  }

  static CGRect cgRectOf(const PageRect& rect) {
    return CGRectMake(rect.minX(), rect.minY(), rect.width(), rect.height());
  }

  static PagePoint pointOf(CGPoint point) {
    return PagePoint(point.x, point.y);
  }

  static PageSize sizeOf(CGSize size) {
    return PageSize(size.width, size.height);
  }

};


#endif

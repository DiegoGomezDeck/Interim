#ifndef PageRect_hpp
#define PageRect_hpp

#include "panels/PagePoint.hpp"
#include "panels/PageSize.hpp"


class PageRect {
private:
  PagePoint _corner;
  PageSize  _size;

public:
  PageRect(double x, double y, double width, double height);

  PageRect(const PagePoint& corner, const PageSize& size);

  double minX() const;

  double minY() const;

  double maxX() const;

  double maxY() const;

  double midX() const;

  double midY() const;

  double width() const;

  double height() const;

  PageSize size() const;

  bool contains(const PagePoint& point) const;

  bool meets(const PageRect& other) const;

  bool operator==(const PageRect& other) const;

};


#endif

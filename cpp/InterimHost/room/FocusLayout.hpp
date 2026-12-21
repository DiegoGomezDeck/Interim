#ifndef FocusLayout_hpp
#define FocusLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class FocusLayout {
private:
  static constexpr double STRIP_SHARE = 0.2;

  const PageRect _page;
  const int      _machines;
  const int      _focused;
  const PageSize _alto;
  const double   _gap;

  bool isRoomOfOne() const;

  double stripThickness() const;

  PageRect focusArea() const;

  PageRect strip() const;

  int thumbnailOf(int machine) const;

public:
  FocusLayout(const PageRect& page, int machines, int focused, const PageSize& alto, double gap);

  PageRect frameOf(int machine) const;

};


#endif

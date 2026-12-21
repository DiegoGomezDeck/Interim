#ifndef FocusLayout_hpp
#define FocusLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class FocusLayout {
private:
  const PageRect _page;
  const PageSize _alto;
  const double   _gap;

public:
  FocusLayout(const PageRect& page, int machines, int focused, const PageSize& alto, double gap);

  PageRect frameOf(int machine) const;

};


#endif

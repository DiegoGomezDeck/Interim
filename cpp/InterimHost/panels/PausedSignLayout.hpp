#ifndef PausedSignLayout_hpp
#define PausedSignLayout_hpp

#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"


class PausedSignLayout {
private:
  const PageRect _uncovered;
  const PageSize _sign;

public:
  PausedSignLayout(const PageRect& uncovered, const PageSize& sign);

  bool fits() const;

  PageRect frame() const;

};


#endif

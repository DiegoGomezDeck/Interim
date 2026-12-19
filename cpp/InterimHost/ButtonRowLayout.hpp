#ifndef ButtonRowLayout_hpp
#define ButtonRowLayout_hpp

#include "PagePoint.hpp"
#include "PageRect.hpp"

#include <optional>


class ButtonRowLayout {
private:
  const PageRect _area;
  const int      _buttons;
  const double   _spacing;

  double buttonWidth() const;

public:
  ButtonRowLayout(const PageRect& area, int buttons, double spacing);

  PageRect frameOf(int column) const;

  std::optional<int> columnAt(const PagePoint& point) const;

};


#endif

#ifndef MouseButtonsLayout_hpp
#define MouseButtonsLayout_hpp

#include "PagePoint.hpp"
#include "PageRect.hpp"
#include "input/MouseButton.hpp"

#include <optional>


class MouseButtonsLayout {
private:
  static constexpr double SPACING = 4;

  const PageRect _area;

  static int columnOf(MouseButton button);

  double buttonWidth() const;

public:
  explicit MouseButtonsLayout(const PageRect& area);

  PageRect frameOf(MouseButton button) const;

  std::optional<MouseButton> buttonAt(const PagePoint& point) const;

};


#endif

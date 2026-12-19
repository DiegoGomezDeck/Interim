#ifndef MouseButtonsLayout_hpp
#define MouseButtonsLayout_hpp

#include "ButtonRowLayout.hpp"
#include "PagePoint.hpp"
#include "PageRect.hpp"
#include "input/MouseButton.hpp"

#include <optional>


class MouseButtonsLayout {
private:
  static constexpr double SPACING = 4;

  const ButtonRowLayout _row;

  static int columnOf(MouseButton button);

public:
  explicit MouseButtonsLayout(const PageRect& area);

  PageRect frameOf(MouseButton button) const;

  std::optional<MouseButton> buttonAt(const PagePoint& point) const;

};


#endif

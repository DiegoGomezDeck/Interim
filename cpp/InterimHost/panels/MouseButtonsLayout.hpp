#ifndef MouseButtonsLayout_hpp
#define MouseButtonsLayout_hpp

#include "input/MouseButton.hpp"
#include "panels/ButtonRowLayout.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"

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

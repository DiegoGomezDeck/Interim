#ifndef MouseButtonTouches_hpp
#define MouseButtonTouches_hpp

#include "MouseButtonListener.hpp"
#include "MouseButtonsLayout.hpp"
#include "PagePoint.hpp"

#include <cstdint>
#include <map>


class MouseButtonTouches {
private:
  MouseButtonListener* const       _listener;
  std::map<uintptr_t, MouseButton> _held;

  bool isHeld(MouseButton button) const;

public:
  explicit MouseButtonTouches(MouseButtonListener* listener);

  void began(uintptr_t touch, const PagePoint& point, const MouseButtonsLayout& layout);

  void ended(uintptr_t touch);

};


#endif

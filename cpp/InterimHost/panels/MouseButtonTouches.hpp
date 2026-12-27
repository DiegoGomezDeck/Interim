#ifndef MouseButtonTouches_hpp
#define MouseButtonTouches_hpp

#include "panels/ButtonListener.hpp"
#include "panels/HeldTouches.hpp"
#include "panels/MouseButtonListener.hpp"
#include "panels/MouseButtonsLayout.hpp"
#include "panels/PagePoint.hpp"

#include <cstdint>


class MouseButtonTouches : private ButtonListener {
private:
  MouseButtonListener* const _listener;
  HeldTouches                _held;

  void buttonDown(int button) override;

  void buttonUp(int button) override;

public:
  explicit MouseButtonTouches(MouseButtonListener* listener);

  void began(uintptr_t touch, const PagePoint& point, const MouseButtonsLayout& layout);

  void ended(uintptr_t touch);

  bool isHeld(MouseButton button) const;

};


#endif

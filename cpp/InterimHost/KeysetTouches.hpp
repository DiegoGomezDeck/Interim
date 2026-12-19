#ifndef KeysetTouches_hpp
#define KeysetTouches_hpp

#include "ButtonListener.hpp"
#include "HeldTouches.hpp"
#include "KeysetLayout.hpp"
#include "KeysetListener.hpp"
#include "PagePoint.hpp"

#include <cstdint>


class KeysetTouches : private ButtonListener {
private:
  KeysetListener* const _listener;
  HeldTouches           _held;

  void buttonDown(int button) override;

  void buttonUp(int button) override;

public:
  explicit KeysetTouches(KeysetListener* listener);

  void began(uintptr_t touch, const PagePoint& point, const KeysetLayout& layout);

  void ended(uintptr_t touch);

  bool isHeld(KeysetKey key) const;

};


#endif

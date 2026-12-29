#ifndef KeysetTouches_hpp
#define KeysetTouches_hpp

#include "panels/ButtonListener.hpp"
#include "panels/HeldTouches.hpp"
#include "panels/KeysetLayout.hpp"
#include "panels/KeysetListener.hpp"
#include "panels/PagePoint.hpp"

#include <cstdint>


class KeysetTouches : private ButtonListener {
private:
  KeysetListener* const _listener;
  HeldTouches           _held;

public:
  explicit KeysetTouches(KeysetListener* listener);

  void began(uintptr_t touch, const PagePoint& point, const KeysetLayout& layout);

  void ended(uintptr_t touch);

  void buttonDown(int button) override;

  void buttonUp(int button) override;

  bool isHeld(KeysetKey key) const;

};


#endif

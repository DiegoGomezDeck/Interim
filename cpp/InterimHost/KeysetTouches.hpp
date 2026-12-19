#ifndef KeysetTouches_hpp
#define KeysetTouches_hpp

#include "KeysetLayout.hpp"
#include "KeysetListener.hpp"
#include "PagePoint.hpp"

#include <cstdint>
#include <map>


class KeysetTouches {
private:
  KeysetListener* const          _listener;
  std::map<uintptr_t, KeysetKey> _held;

public:
  explicit KeysetTouches(KeysetListener* listener);

  void began(uintptr_t touch, const PagePoint& point, const KeysetLayout& layout);

  void ended(uintptr_t touch);

  bool isHeld(KeysetKey key) const;

};


#endif

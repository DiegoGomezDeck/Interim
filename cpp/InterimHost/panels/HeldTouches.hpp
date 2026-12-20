#ifndef HeldTouches_hpp
#define HeldTouches_hpp

#include "panels/ButtonListener.hpp"

#include <cstdint>
#include <map>


class HeldTouches {
private:
  ButtonListener* const    _listener;
  std::map<uintptr_t, int> _held;

public:
  explicit HeldTouches(ButtonListener* listener);

  void began(uintptr_t touch, int button);

  void ended(uintptr_t touch);

  bool isHeld(int button) const;

};


#endif

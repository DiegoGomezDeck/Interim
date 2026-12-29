#ifndef HeldTouches_hpp
#define HeldTouches_hpp

#include "panels/ButtonListener.hpp"

#include <cstdint>
#include <map>


class HeldTouches {
private:
  std::map<uintptr_t, int> _held;

public:
  HeldTouches();

  void began(uintptr_t touch, int button, ButtonListener* listener);

  void ended(uintptr_t touch, ButtonListener* listener);

  bool isHeld(int button) const;

};


#endif

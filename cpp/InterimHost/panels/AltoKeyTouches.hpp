#ifndef AltoKeyTouches_hpp
#define AltoKeyTouches_hpp

#include "panels/AltoKeyListener.hpp"
#include "panels/AltoKeyboardLayout.hpp"
#include "panels/PagePoint.hpp"

#include <cstdint>
#include <map>
#include <vector>


class AltoKeyTouches {
private:
  AltoKeyListener* const                    _listener;
  std::map<uintptr_t, std::vector<AltoKey>> _held;

public:
  explicit AltoKeyTouches(AltoKeyListener* listener);

  void began(uintptr_t touch, const PagePoint& point, const AltoKeyboardLayout& layout);

  void ended(uintptr_t touch);

  bool isHeld(AltoKey key) const;

  bool isAbortHeld() const;

};


#endif

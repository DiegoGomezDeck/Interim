#ifndef FingerTap_hpp
#define FingerTap_hpp

#include "input/MouseButton.hpp"

#include <optional>


class FingerTap {
public:
  static constexpr int MOST_FINGERS = 3;

  static std::optional<MouseButton> buttonOf(int fingers);

};


#endif

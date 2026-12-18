#ifndef InputDevices_iPad_hpp
#define InputDevices_iPad_hpp

#include "HIDKeyCodes.hpp"
#include "PacedInput.hpp"


class InputDevices_iPad {
private:
  PacedInput* const _input;
  const HIDKeyCodes _codes;

public:
  explicit InputDevices_iPad(PacedInput* input);

  bool keyDown(int usage);

  bool keyUp(int usage);

};


#endif

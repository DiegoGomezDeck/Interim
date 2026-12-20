#ifndef InputDevicesComparison_hpp
#define InputDevicesComparison_hpp

#include "input/InputDevices.hpp"
#include "input/Keyboard.hpp"
#include "input/PacedInput.hpp"

#include <vector>


class InputDevicesComparison {
private:
  static const int UTILIN            = 0177030;
  static const int KBDAD             = 0177034;
  static const int MOUSE_POLLS       = 20000;
  static const int MRT_WAKEUP_CYCLES = 224;

public:
  static bool buttonsReadAlike(const InputDevices& devices, const InputDevices& expected) {
    return devices.read(UTILIN) == expected.read(UTILIN);
  }

  static bool keyboardsReadAlike(const InputDevices& devices, const InputDevices& expected) {
    for (int word = 0; word < Keyboard::WORDS; word++) {
      if (devices.read(KBDAD + word) != expected.read(KBDAD + word)) {
        return false;
      }
    }
    return true;
  }

  static std::vector<int> motion(PacedInput* input, InputDevices* devices) {
    std::vector<int> polls;
    for (int poll = 0; poll < MOUSE_POLLS; poll++) {
      input->mouseHand()->elapse(MRT_WAKEUP_CYCLES);
      polls.push_back(devices->mouse()->readMouse());
    }
    return polls;
  }

};


#endif

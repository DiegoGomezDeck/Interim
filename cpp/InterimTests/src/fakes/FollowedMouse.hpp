#ifndef FollowedMouse_hpp
#define FollowedMouse_hpp

#include "fakes/IOAreaFake.hpp"
#include "fakes/MouseMicrocodeFake.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseFollower.hpp"
#include "input/MouseLocation.hpp"
#include "input/PacedInput.hpp"
#include "memory/XMMainMemory.hpp"


class FollowedMouse {
private:
  static const int MRT_WAKEUP_CYCLES = 224;

  IOAreaFake    _ioArea;
  XMMainMemory  _mainMemory;
  InputDevices  _devices;
  PacedInput    _input;

public:
  const MouseLocation location;
  MouseMicrocodeFake  microcode;
  MouseFollower       follower;

  FollowedMouse() :
    _ioArea(),
    _mainMemory(&_ioArea),
    _devices(),
    _input(&_devices),
    location(&_mainMemory),
    microcode(_devices.mouse(), &_mainMemory),
    follower(&location, &_input)
  {
  }

  void dragBy(int dx, int dy) {
    _input.mouseMoved(dx, dy);
  }

  void runFrame(int polls) {
    follower.step();
    for (int poll = 0; poll < polls; poll++) {
      _input.mouseHand()->elapse(MRT_WAKEUP_CYCLES);
      microcode.poll(1);
    }
  }

};


#endif

#ifndef FocusableMachineSpy_hpp
#define FocusableMachineSpy_hpp

#include "PointerSpy.hpp"
#include "audio/AudioSink.hpp"
#include "input/InputDevices.hpp"
#include "input/PacedInput.hpp"
#include "input/Pointer.hpp"
#include "room/FocusableMachine.hpp"

#include <stddef.h>


class FocusableMachineSpy : public FocusableMachine {
private:
  InputDevices _devices;
  PacedInput   _input;
  PointerSpy   _pointer;
  AudioSink*   _audioSink;

public:
  FocusableMachineSpy() :
  _devices(),
  _input(&_devices),
  _pointer(),
  _audioSink(NULL)
  {
  }

  const InputDevices& devices() const {
    return _devices;
  }

  PacedInput* input() override {
    return &_input;
  }

  Pointer* pointer() override {
    return &_pointer;
  }

  const PointerSpy& pointerSpy() const {
    return _pointer;
  }

  void connectAudioSink(AudioSink* sink) override {
    _audioSink = sink;
  }

  bool isHeardThrough(const AudioSink* sink) const {
    return _audioSink == sink;
  }

};


#endif

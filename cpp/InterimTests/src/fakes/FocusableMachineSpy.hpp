#ifndef FocusableMachineSpy_hpp
#define FocusableMachineSpy_hpp

#include "audio/AudioSink.hpp"
#include "input/InputDevices.hpp"
#include "input/PacedInput.hpp"
#include "room/FocusableMachine.hpp"

#include <stddef.h>


class FocusableMachineSpy : public FocusableMachine {
private:
  InputDevices _devices;
  PacedInput   _input;
  AudioSink*   _audioSink;

public:
  FocusableMachineSpy() :
  _devices(),
  _input(&_devices),
  _audioSink(NULL)
  {
  }

  const InputDevices& devices() const {
    return _devices;
  }

  PacedInput* input() override {
    return &_input;
  }

  void connectAudioSink(AudioSink* sink) override {
    _audioSink = sink;
  }

  bool isHeardThrough(const AudioSink* sink) const {
    return _audioSink == sink;
  }

};


#endif

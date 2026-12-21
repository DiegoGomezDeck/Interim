#ifndef NoMachine_hpp
#define NoMachine_hpp

#include "audio/AudioSink.hpp"
#include "input/InputDevices.hpp"
#include "input/PacedInput.hpp"
#include "room/FocusableMachine.hpp"


class NoMachine : public FocusableMachine {
private:
  InputDevices _devices;
  PacedInput   _input;

public:
  NoMachine();

  PacedInput* input() override;

  void connectAudioSink(AudioSink* sink) override;

};


#endif

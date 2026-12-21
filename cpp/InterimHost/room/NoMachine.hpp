#ifndef NoMachine_hpp
#define NoMachine_hpp

#include "audio/AudioSink.hpp"
#include "input/InputDevices.hpp"
#include "input/NoPointer.hpp"
#include "input/PacedInput.hpp"
#include "input/Pointer.hpp"
#include "room/FocusableMachine.hpp"


class NoMachine : public FocusableMachine {
private:
  InputDevices _devices;
  PacedInput   _input;
  NoPointer    _pointer;

public:
  NoMachine();

  PacedInput* input() override;

  Pointer* pointer() override;

  void connectAudioSink(AudioSink* sink) override;

};


#endif

#ifndef PacedInputMachineFake_hpp
#define PacedInputMachineFake_hpp

#include "audio/AudioSink.hpp"
#include "input/NoPointer.hpp"
#include "input/PacedInput.hpp"
#include "input/Pointer.hpp"
#include "room/FocusableMachine.hpp"


class PacedInputMachineFake : public FocusableMachine {
private:
  PacedInput* const _input;
  NoPointer         _pointer;

public:
  explicit PacedInputMachineFake(PacedInput* input) :
  _input(input),
  _pointer()
  {
  }

  PacedInput* input() override {
    return _input;
  }

  Pointer* pointer() override {
    return &_pointer;
  }

  void connectAudioSink(AudioSink*) override {
  }

};


#endif

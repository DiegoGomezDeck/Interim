#ifndef PacedInputMachineFake_hpp
#define PacedInputMachineFake_hpp

#include "audio/AudioSink.hpp"
#include "input/PacedInput.hpp"
#include "room/FocusableMachine.hpp"


class PacedInputMachineFake : public FocusableMachine {
private:
  PacedInput* const _input;

public:
  explicit PacedInputMachineFake(PacedInput* input) :
  _input(input)
  {
  }

  PacedInput* input() override {
    return _input;
  }

  void connectAudioSink(AudioSink*) override {
  }

};


#endif

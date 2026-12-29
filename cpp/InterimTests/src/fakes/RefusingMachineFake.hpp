#ifndef RefusingMachineFake_hpp
#define RefusingMachineFake_hpp

#include "audio/AudioSink.hpp"
#include "input/NoPointer.hpp"
#include "input/PacedInput.hpp"
#include "input/Pointer.hpp"
#include "room/FocusableMachine.hpp"

#include <stdexcept>


class RefusingMachineFake : public FocusableMachine {
private:
  NoPointer _pointer;

public:
  RefusingMachineFake() :
    _pointer()
  {
  }

  PacedInput* input() override {
    throw std::runtime_error("this Alto takes no input");
  }

  Pointer* pointer() override {
    return &_pointer;
  }

  void connectAudioSink(AudioSink*) override {
  }

};


#endif

#ifndef FocusableMachine_hpp
#define FocusableMachine_hpp

#include "audio/AudioSink.hpp"
#include "input/PacedInput.hpp"


class FocusableMachine {
public:
  virtual ~FocusableMachine() {
  }

  virtual PacedInput* input() = 0;

  virtual void connectAudioSink(AudioSink* sink) = 0;

};


#endif

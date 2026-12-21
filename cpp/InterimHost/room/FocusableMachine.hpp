#ifndef FocusableMachine_hpp
#define FocusableMachine_hpp

#include "audio/AudioSink.hpp"
#include "input/PacedInput.hpp"
#include "input/Pointer.hpp"


class FocusableMachine {
public:
  virtual ~FocusableMachine() {
  }

  virtual PacedInput* input() = 0;

  virtual Pointer* pointer() = 0;

  virtual void connectAudioSink(AudioSink* sink) = 0;

};


#endif

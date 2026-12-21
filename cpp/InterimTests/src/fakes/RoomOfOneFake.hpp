#ifndef RoomOfOneFake_hpp
#define RoomOfOneFake_hpp

#include "PacedInputMachineFake.hpp"
#include "audio/NoAudioSink.hpp"
#include "input/PacedInput.hpp"
#include "room/RoomFocus.hpp"


class RoomOfOneFake {
private:
  PacedInputMachineFake _machine;
  NoAudioSink           _silence;
  RoomFocus             _focus;

public:
  explicit RoomOfOneFake(PacedInput* input) :
  _machine(input),
  _silence(),
  _focus({ &_machine }, &_silence)
  {
  }

  RoomOfOneFake(const RoomOfOneFake&) = delete;

  RoomOfOneFake& operator=(const RoomOfOneFake&) = delete;

  RoomFocus* focus() {
    return &_focus;
  }

};


#endif

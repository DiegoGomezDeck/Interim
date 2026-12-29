#ifndef RoomOfOneFake_hpp
#define RoomOfOneFake_hpp

#include "PacedInputMachineFake.hpp"
#include "audio/NoAudioSink.hpp"
#include "input/PacedInput.hpp"
#include "room/NoRoomLock.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomLock.hpp"
#include "room/SingleMachineFocus.hpp"


class RoomOfOneFake {
private:
  PacedInputMachineFake _machine;
  NoAudioSink           _silence;
  SingleMachineFocus    _focus;
  NoRoomLock            _lock;

public:
  explicit RoomOfOneFake(PacedInput* input) :
  _machine(input),
  _silence(),
  _focus(&_machine, &_silence),
  _lock()
  {
  }

  RoomOfOneFake(const RoomOfOneFake&) = delete;

  RoomOfOneFake& operator=(const RoomOfOneFake&) = delete;

  RoomFocus* focus() {
    return &_focus;
  }

  RoomLock* lock() {
    return &_lock;
  }

};


#endif

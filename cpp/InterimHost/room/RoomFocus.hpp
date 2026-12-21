#ifndef RoomFocus_hpp
#define RoomFocus_hpp

#include "audio/AudioSink.hpp"
#include "audio/NoAudioSink.hpp"
#include "input/PacedInput.hpp"
#include "input/Pointer.hpp"
#include "room/FocusableMachine.hpp"
#include "room/MachineFocus.hpp"
#include "room/NoMachine.hpp"

#include <vector>


class RoomFocus : public MachineFocus {
private:
  const std::vector<FocusableMachine*> _machines;
  AudioSink* const                     _speaker;
  NoAudioSink                          _silence;
  NoMachine                            _noMachine;
  FocusableMachine*                    _focused;

  bool isRoomOfOne() const;

  void focusOn(FocusableMachine* machine);

public:
  RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink* speaker);

  RoomFocus(const RoomFocus&) = delete;

  RoomFocus& operator=(const RoomFocus&) = delete;

  void focus(int machine) override;

  void overview() override;

  PacedInput* input();

  Pointer* pointer();

};


#endif

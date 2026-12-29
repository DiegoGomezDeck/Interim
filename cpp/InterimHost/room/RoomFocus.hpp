#ifndef RoomFocus_hpp
#define RoomFocus_hpp

#include "audio/AudioSink.hpp"
#include "audio/NoAudioSink.hpp"
#include "input/PacedInput.hpp"
#include "input/Pointer.hpp"
#include "room/FocusableMachine.hpp"
#include "room/MachineFocus.hpp"
#include "room/NoMachine.hpp"

#include <string>
#include <vector>


class RoomFocus : public MachineFocus {
private:
  const std::vector<FocusableMachine*> _machines;
  AudioSink* const                     _speaker;
  NoAudioSink                          _silence;
  NoMachine                            _noMachine;
  FocusableMachine*                    _focused;
  bool                                 _isPaused;

  FocusableMachine* listener();

  void focusOn(FocusableMachine* machine);

protected:
  RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink* speaker, FocusableMachine* focused);

public:
  RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink* speaker);

  RoomFocus(const RoomFocus&) = delete;

  RoomFocus& operator=(const RoomFocus&) = delete;

  void focus(int machine) override;

  void overview() override;

  void pause();

  void resume();

  PacedInput* input();

  Pointer* pointer();

  void paste(const std::string& text);

};


#endif

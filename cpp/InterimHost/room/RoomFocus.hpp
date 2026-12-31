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
  const bool                           _movesTheSpeaker;
  NoAudioSink                          _silence;
  NoMachine                            _noMachine;
  FocusableMachine*                    _focused;
  bool                                 _isPaused;

  FocusableMachine* listener();

  void connect(FocusableMachine* machine, AudioSink* sink) const;

  void focusOn(FocusableMachine* machine);

protected:
  RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink* speaker, FocusableMachine* focused);

public:
  explicit RoomFocus(const std::vector<FocusableMachine*>& machines);

  RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink* speaker);

  RoomFocus(const RoomFocus&) = delete;

  RoomFocus& operator=(const RoomFocus&) = delete;

  void focus(int machine) override;

  void overview();

  void pause();

  void resume();

  PacedInput* input();

  Pointer* pointer();

  void paste(const std::string& text);

};


#endif

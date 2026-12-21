#ifndef Interim_iOS_hpp
#define Interim_iOS_hpp

#include "AudioOutput_iOS.hpp"
#include "HostClock.hpp"
#include "InputDevices_iOS.hpp"
#include "InterimMachine_iOS.hpp"
#include "Room.hpp"
#include "input/Pointer.hpp"
#include "network/PeerCable.hpp"
#include "room/FocusableMachine.hpp"
#include "room/NoRoomLock.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomView.hpp"
#include "screen/AltoScreen.hpp"

#include <memory>
#include <string>
#include <vector>

@class AltoScreenView;
@class InfoView;
@class PrintTrayView;


class Interim_iOS : public HostClock {
private:
  AudioOutput_iOS                                        _audioOutput;
  const std::vector<std::unique_ptr<InterimMachine_iOS>> _machines;
  RoomFocus                                              _focus;
  RoomView                                               _view;
  NoRoomLock                                             _lock;
  InputDevices_iOS                                       _input;

  static std::vector<std::unique_ptr<InterimMachine_iOS>> machinesOf(const std::string& promFolder, const Room& room, const std::string& restricted, HostClock* clock);

  std::vector<FocusableMachine*> focusableMachines() const;

public:
  Interim_iOS(const std::string& promFolder, const Room& room, const std::string& restricted);

  Interim_iOS(const Interim_iOS&) = delete;

  Interim_iOS& operator=(const Interim_iOS&) = delete;

  void step();

  int size() const;

  InterimMachine_iOS* machine(int index) const;

  RoomView* view();

  InterimMachine_iOS* shownMachine() const;

  AltoScreenView* screenView() const;

  InfoView* panelInfoView() const;

  PrintTrayView* printTrayView() const;

  InputDevices_iOS* input();

  Pointer* pointer();

  const AltoScreen* screen() const;

  const PeerCable* peerCable() const;

  long long cycles() const;

  double nowMillis() override;

};


#endif

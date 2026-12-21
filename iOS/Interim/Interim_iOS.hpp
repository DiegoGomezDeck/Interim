#ifndef Interim_iOS_hpp
#define Interim_iOS_hpp

#include "AudioOutput_iOS.hpp"
#include "HostClock.hpp"
#include "InputDevices_iOS.hpp"
#include "InterimMachine_iOS.hpp"
#include "Run.hpp"
#include "input/HostPointer.hpp"
#include "network/PeerCable.hpp"
#include "screen/AltoScreen.hpp"

#include <string>

@class AltoScreenView;
@class InfoView;


class Interim_iOS : public HostClock {
private:
  AudioOutput_iOS    _audioOutput;
  InterimMachine_iOS _machine;
  InputDevices_iOS   _input;

public:
  Interim_iOS(const std::string& promFolder, const Run& run, const std::string& restricted);

  Interim_iOS(const Interim_iOS&) = delete;

  Interim_iOS& operator=(const Interim_iOS&) = delete;

  void step();

  InterimMachine_iOS* shownMachine();

  AltoScreenView* screenView() const;

  InfoView* panelInfoView() const;

  InputDevices_iOS* input();

  HostPointer* pointer();

  const AltoScreen* screen() const;

  const PeerCable* peerCable() const;

  long long cycles() const;

  double nowMillis() override;

};


#endif

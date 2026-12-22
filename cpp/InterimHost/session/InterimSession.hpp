#ifndef InterimSession_hpp
#define InterimSession_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "audio/AudioSink.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "input/HostPointer.hpp"
#include "input/MouseFollower.hpp"
#include "input/MouseLocation.hpp"
#include "input/PacedInput.hpp"
#include "room/FocusableMachine.hpp"
#include "screen/AltoScreen.hpp"
#include "screen/FrameBufferScreen.hpp"
#include "session/EthernetCable.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/NoEthernetCable.hpp"
#include "session/PrintTray.hpp"
#include "session/RealTimePacer.hpp"
#include "session/SpeedMeter.hpp"
#include "system/Alto.hpp"
#include "system/AltoSystem.hpp"

#include <string>


class InterimSession : public FocusableMachine {
private:
  Alto                      _alto;
  const MouseLocation       _mouseLocation;
  FrameBufferScreen         _screen;
  AltoHardwareActivity      _activity;
  RealTimePacer             _pacer;
  PacedInput                _input;
  MouseFollower             _mouseFollower;
  HostPointer               _pointer;
  SpeedMeter                _speedMeter;
  NoEthernetCable           _noCable;
  EthernetCable*            _cable;
  PrintTray                 _printTray;
  InterimSessionHost* const _host;
  bool                      _haltedAtFrameStart;
  double                    _frameStartMillis;

  void startFrame(double startMillis);

  void endFrame();

  void measureSpeed(double startMillis);

  void showHaltOnce(bool wasHalted);

public:
  InterimSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, InterimSessionHost* host);

  InterimSession(const InterimSession&) = delete;

  InterimSession& operator=(const InterimSession&) = delete;

  AltoHardware* machine();

  void loadPack(DiskUnit unit, DiskPack* pack);

  void connectTrident();

  void loadTridentPack(int drive, DiskPack* pack);

  void connectAudioSink(AudioSink* sink) override;

  void plugIntoCable(EthernetCable* cable);

  void connectDover();

  const PrintTray& printTray() const;

  const AltoScreen* screen() const;

  PacedInput* input() override;

  HostPointer* pointer() override;

  void step();

  long long cycles() const;

  bool isHalted() const;

  const std::string& haltReason() const;

};


#endif

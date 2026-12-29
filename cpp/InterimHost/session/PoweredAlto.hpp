#ifndef PoweredAlto_hpp
#define PoweredAlto_hpp

#include "activity/AltoHardwareActivity.hpp"
#include "audio/AudioSink.hpp"
#include "audio/Loudspeaker.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "input/HostPointer.hpp"
#include "input/MouseFollower.hpp"
#include "input/MouseLocation.hpp"
#include "screen/FrameBufferScreen.hpp"
#include "session/RealTimePacer.hpp"
#include "session/SpeedMeter.hpp"
#include "system/Alto.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoSystem.hpp"


class PoweredAlto {
private:
  Alto                    _alto;
  const MouseLocation     _mouseLocation;
  const FrameBufferScreen _screen;
  AltoHardwareActivity    _activity;
  Loudspeaker             _loudspeaker;
  RealTimePacer           _pacer;
  MouseFollower           _mouseFollower;
  HostPointer             _pointer;
  SpeedMeter              _speedMeter;

public:
  PoweredAlto(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, const AltoBoards& boards);

  PoweredAlto(const PoweredAlto&) = delete;

  PoweredAlto& operator=(const PoweredAlto&) = delete;

  Alto* alto();

  const Alto* alto() const;

  const FrameBufferScreen* screen() const;

  AltoHardwareActivity* activity();

  RealTimePacer* pacer();

  MouseFollower* mouseFollower();

  HostPointer* pointer();

  SpeedMeter* speedMeter();

  void loadPack(DiskUnit unit, DiskPack* pack);

  void loadTridentPack(int drive, DiskPack* pack);

  void connectAudioDAC(AudioSink* sink);

  void connectLoudspeaker(AudioSink* sink);

  void plugLoudspeaker();

};


#endif

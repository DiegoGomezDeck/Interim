#ifndef RoomPage_Emscripten_hpp
#define RoomPage_Emscripten_hpp

#include "AudioOutput_Emscripten.hpp"
#include "Room.hpp"
#include "RoomLane.hpp"
#include "panels/PagePoint.hpp"
#include "panels/PageRect.hpp"
#include "panels/PageSize.hpp"
#include "room/CableLight.hpp"
#include "room/MachineFocus.hpp"
#include "room/PinchGesture.hpp"
#include "room/RoomStage.hpp"
#include "room/RoomWiring.hpp"
#include "room/WheelPinch.hpp"

#include <emscripten/val.h>

#include <vector>


class RoomPage_Emscripten : public MachineFocus {
private:
  const int                   _machines;
  const std::vector<RoomLane> _lanes;
  AudioOutput_Emscripten      _audioOutput;
  RoomStage                   _stage;
  PinchGesture                _fingers;
  WheelPinch                  _trackpad;
  CableLight                  _cableLight;

  static emscripten::val arrowOf(const PageRect& icon, const PageRect& place);

  static emscripten::val stickerOn(const PageRect& monitor);

public:
  RoomPage_Emscripten(const Room& room, const PageSize& alto);

  RoomPage_Emscripten(const RoomPage_Emscripten&) = delete;

  RoomPage_Emscripten& operator=(const RoomPage_Emscripten&) = delete;

  RoomStage* stage();

  void fingersBegan();

  bool fingersMoved(double scale, const PagePoint& point);

  bool wheelTurned(double delta, double millis, const PagePoint& point);

  emscripten::val placement() const;

  emscripten::val cableLit(int machine, const emscripten::val& lights);

  emscripten::val lanes() const;

  void focus(int machine) override;

  void play(int machine, const emscripten::val& cycles, const emscripten::val& samples);

  void playNoises(int machine, const emscripten::val& cycles, const emscripten::val& noises, const emscripten::val& sizes);

  bool isHardwareSoundOn();

  void switchHardwareSoundTo(bool on);

  bool areFansAndMotorsOn();

  void switchFansAndMotorsTo(bool on);

};


#endif

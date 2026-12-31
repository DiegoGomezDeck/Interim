#include "RoomHardwareSound.hpp"

#include "SharedConversions.hpp"
#include "hardwaresound/SoundMath.hpp"


RoomHardwareSound::RoomHardwareSound(int altos, int framesPerSecond) :
  _waveforms(),
  _altos(),
  _notChosen(SharedConversions::toFloat(SoundMath::decibels(NOT_CHOSEN))),
  _focused(0),
  _isOn(true),
  _areFansAndMotorsOn(true)
{
  for (int alto = 0; alto < altos; alto++) {
    _altos.push_back(new AltoHardwareSound(&_waveforms, AltoVoice(alto), framesPerSecond));
  }
}

RoomHardwareSound::~RoomHardwareSound() {
  for (const AltoHardwareSound* alto : _altos) {
    delete alto;
  }
}

HardwareNoiseSink* RoomHardwareSound::noisesOf(int alto) const {
  return _altos.at(SharedConversions::toIndex(alto));
}

void RoomHardwareSound::focus(int alto) {
  _focused = alto;
}

void RoomHardwareSound::switchTo(bool on) {
  _isOn = on;
}

bool RoomHardwareSound::isOn() const {
  return _isOn;
}

void RoomHardwareSound::switchFansAndMotorsTo(bool on) {
  _areFansAndMotorsOn = on;
  for (AltoHardwareSound* alto : _altos) {
    alto->hearFansAndMotors(on);
  }
}

bool RoomHardwareSound::areFansAndMotorsOn() const {
  return _areFansAndMotorsOn;
}

float RoomHardwareSound::loudnessOf(int alto) const {
  return alto == _focused ? 1.0f : _notChosen;
}

float RoomHardwareSound::nextLevel() {
  float sum = 0;
  for (int alto = 0; alto < SharedConversions::toInt(_altos.size()); alto++) {
    sum += _altos[SharedConversions::toIndex(alto)]->nextLevel() * loudnessOf(alto);
  }
  return _isOn ? sum : 0;
}

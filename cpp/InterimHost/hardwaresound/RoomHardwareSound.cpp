#include "RoomHardwareSound.hpp"

#include "SharedConversions.hpp"


RoomHardwareSound::RoomHardwareSound(int altos, int framesPerSecond) :
  _waveforms(),
  _altos(),
  _loudness(),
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
  _loudness.focus(alto);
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

float RoomHardwareSound::nextLevel() {
  float sum = 0;
  for (int alto = 0; alto < SharedConversions::toInt(_altos.size()); alto++) {
    sum += _altos[SharedConversions::toIndex(alto)]->nextLevel() * _loudness.of(alto);
  }
  return _isOn ? sum : 0;
}

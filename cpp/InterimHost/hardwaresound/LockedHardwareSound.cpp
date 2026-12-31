#include "LockedHardwareSound.hpp"

#include "SharedConversions.hpp"
#include "audio/SoundMixer.hpp"


LockedHardwareSound::LockedHardwareSound(int altos, RoomHardwareSound* sound) :
  _sound(sound),
  _mutex(),
  _noises()
{
  for (int alto = 0; alto < altos; alto++) {
    _noises.push_back(std::make_unique<LockedHardwareNoises>(sound->noisesOf(alto), &_mutex));
  }
}

HardwareNoiseSink* LockedHardwareSound::noisesOf(int alto) const {
  return _noises.at(SharedConversions::toIndex(alto)).get();
}

void LockedHardwareSound::focus(int alto) {
  const std::lock_guard<std::mutex> lock(_mutex);
  _sound->focus(alto);
}

void LockedHardwareSound::switchTo(bool on) {
  const std::lock_guard<std::mutex> lock(_mutex);
  _sound->switchTo(on);
}

void LockedHardwareSound::switchFansAndMotorsTo(bool on) {
  const std::lock_guard<std::mutex> lock(_mutex);
  _sound->switchFansAndMotorsTo(on);
}

void LockedHardwareSound::mixInto(float* levels, int frames) {
  const std::lock_guard<std::mutex> lock(_mutex);
  for (int frame = 0; frame < frames; frame++) {
    levels[frame] = SoundMixer::playable(levels[frame] + _sound->nextLevel());
  }
}

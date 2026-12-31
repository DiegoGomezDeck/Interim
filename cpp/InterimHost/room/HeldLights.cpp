#include "HeldLights.hpp"


HeldLights::HeldLights() :
  _lights(),
  _hasPrinted(false)
{
  for (int light = 0; light < AltoLights::COUNT; light++) {
    _cyclesLeft[light] = 0;
  }
}

int HeldLights::cyclesHeld(int light) {
  if (light == AltoLights::DOVER) {
    return SHEET_CYCLES;
  }
  return AltoLights::isSound(light) ? SOUND_CYCLES : FLASH_CYCLES;
}

void HeldLights::printed() {
  _hasPrinted = true;
}

bool HeldLights::ran(const AltoHardwareActivity& activity) {
  return ran(AltoLights::of(activity), activity.frameCycles());
}

bool HeldLights::ran(const AltoLights& now, int cycles) {
  bool changed = false;
  for (int light = 0; light < AltoLights::DOVER; light++) {
    if (changes(light, now.work(light), cycles)) {
      changed = true;
    }
  }
  if (changes(AltoLights::DOVER, _hasPrinted ? DeviceWork::GIVING_OUT : DeviceWork::IDLE, cycles)) {
    changed = true;
  }
  _hasPrinted = false;
  if (now.work(AltoLights::AUDIO_DAC) != DeviceWork::IDLE && _lights.changeVolumeTo(now.volume())) {
    changed = true;
  }
  return changed;
}

bool HeldLights::changes(int light, DeviceWork work, int cycles) {
  if (work != DeviceWork::IDLE) {
    _cyclesLeft[light] = cyclesHeld(light);
    return _lights.changeTo(light, work);
  }
  if (_cyclesLeft[light] > cycles) {
    _cyclesLeft[light] -= cycles;
    return false;
  }
  _cyclesLeft[light] = 0;
  return _lights.changeTo(light, DeviceWork::IDLE);
}

void HeldLights::turnOff() {
  _hasPrinted = false;
  for (int light = 0; light < AltoLights::COUNT; light++) {
    _lights.show(light, DeviceWork::IDLE);
    _cyclesLeft[light] = 0;
  }
  _lights.changeVolumeTo(AltoLights().volume());
}

const AltoLights& HeldLights::lights() const {
  return _lights;
}

#include "HeldLights.hpp"


HeldLights::HeldLights() :
  _lights(),
  _hasPrinted(false),
  _hasTyped(false)
{
  for (int light = 0; light < AltoLights::COUNT; light++) {
    _cyclesLeft[light] = 0;
  }
}

int HeldLights::cyclesHeld(int light) {
  if (light == AltoLights::DOVER) {
    return SHEET_CYCLES;
  }
  return AltoLights::isSound(light) || light == AltoLights::HYTYPE ? SOUND_CYCLES : FLASH_CYCLES;
}

void HeldLights::printed() {
  _hasPrinted = true;
}

void HeldLights::typed() {
  _hasTyped = true;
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
  if (changes(AltoLights::DOVER, workOf(_hasPrinted), cycles)) {
    changed = true;
  }
  if (changes(AltoLights::HYTYPE, workOf(_hasTyped), cycles)) {
    changed = true;
  }
  _hasPrinted = false;
  _hasTyped   = false;
  if (now.work(AltoLights::AUDIO_DAC) != DeviceWork::IDLE && _lights.changeVolumeTo(now.volume())) {
    changed = true;
  }
  return changed;
}

DeviceWork HeldLights::workOf(bool hasWritten) {
  return hasWritten ? DeviceWork::GIVING_OUT : DeviceWork::IDLE;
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
  _hasTyped   = false;
  for (int light = 0; light < AltoLights::COUNT; light++) {
    _lights.show(light, DeviceWork::IDLE);
    _cyclesLeft[light] = 0;
  }
  _lights.changeVolumeTo(AltoLights().volume());
}

const AltoLights& HeldLights::lights() const {
  return _lights;
}

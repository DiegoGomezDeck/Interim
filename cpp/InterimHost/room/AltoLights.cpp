#include "AltoLights.hpp"

#include "room/DrawingColors.hpp"


AltoLights::AltoLights() :
  _volume(WHOLE)
{
  for (int light = 0; light < COUNT; light++) {
    _works[light] = DeviceWork::IDLE;
  }
}

AltoLights AltoLights::of(const AltoHardwareActivity& activity) {
  AltoLights lights;
  lights.show(FIRST_DIABLO, workOf(activity.lights(DiskUnit::DP0).isReading(), activity.lights(DiskUnit::DP0).isWriting()));
  lights.show(SECOND_DIABLO, workOf(activity.lights(DiskUnit::DP1).isReading(), activity.lights(DiskUnit::DP1).isWriting()));
  lights.show(AUDIO_DAC, workOf(activity.dacSwing() > 0, false));
  lights.show(LOUDSPEAKER, workOf(activity.isLoudspeakerSounding(), false));
  for (int drive = 0; drive < AltoHardwareActivity::TRIDENT_DRIVES; drive++) {
    lights.show(FIRST_TRIDENT + drive, workOf(activity.tridentLights(drive).isReading(), activity.tridentLights(drive).isWriting()));
  }
  lights.showVolume(volumeOf(activity.dacSwing()));
  return lights;
}

DeviceWork AltoLights::workOf(bool isReading, bool isWriting) {
  if (isWriting) {
    return DeviceWork::GIVING_OUT;
  }
  return isReading ? DeviceWork::TAKING_IN : DeviceWork::IDLE;
}

DeviceWork AltoLights::workOf(const CableActivity& cable) {
  return cable.hasCollided() ? DeviceWork::COLLIDING : workOf(cable.isReceiving(), cable.isSending());
}

double AltoLights::volumeOf(int swing) {
  if (swing == 0 || swing >= LOUD) {
    return WHOLE;
  }
  return swing >= SOFT ? HALF : DIM;
}

int AltoLights::indexOf(const AltoDevice& device) {
  switch (device.kind()) {
    case DeviceKind::AUDIO_DAC:
      return AUDIO_DAC;
    case DeviceKind::LOUDSPEAKER:
      return LOUDSPEAKER;
    case DeviceKind::FIRST_DIABLO:
      return FIRST_DIABLO;
    case DeviceKind::SECOND_DIABLO:
      return SECOND_DIABLO;
    case DeviceKind::TRIDENT_T80:
    case DeviceKind::TRIDENT_T300:
      return FIRST_TRIDENT + device.drive();
    case DeviceKind::DOVER:
      return DOVER;
    case DeviceKind::HYTYPE:
      return HYTYPE;
  }
  return NONE;
}

bool AltoLights::isSound(int light) {
  return light == AUDIO_DAC || light == LOUDSPEAKER;
}

void AltoLights::show(int light, DeviceWork work) {
  _works[light] = work;
}

void AltoLights::showVolume(double volume) {
  _volume = volume;
}

bool AltoLights::changeTo(int light, DeviceWork work) {
  if (_works[light] == work) {
    return false;
  }
  _works[light] = work;
  return true;
}

bool AltoLights::changeVolumeTo(double volume) {
  if (_volume == volume) {
    return false;
  }
  _volume = volume;
  return true;
}

DeviceWork AltoLights::work(int light) const {
  return _works[light];
}

double AltoLights::volume() const {
  return _volume;
}

double AltoLights::brightness(int light) const {
  return light == AUDIO_DAC ? _volume : WHOLE;
}

int AltoLights::color(int light) const {
  switch (_works[light]) {
    case DeviceWork::IDLE:
      return DrawingColors::LIGHT;
    case DeviceWork::TAKING_IN:
      return DrawingColors::INCOMING;
    case DeviceWork::GIVING_OUT:
      return DrawingColors::OUTGOING;
    case DeviceWork::COLLIDING:
      return DrawingColors::CLASHING;
  }
  return DrawingColors::LIGHT;
}

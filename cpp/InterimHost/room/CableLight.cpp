#include "CableLight.hpp"

#include "SharedConversions.hpp"
#include "room/DrawingColors.hpp"


CableLight::CableLight(int machines) :
  _transceivers()
{
  for (int machine = 0; machine < machines; machine++) {
    _transceivers.push_back(DeviceWork::IDLE);
  }
}

void CableLight::show(int machine, DeviceWork transceiver) {
  _transceivers[SharedConversions::toIndex(machine)] = transceiver;
}

bool CableLight::hasOneAt(DeviceWork work) const {
  for (const DeviceWork transceiver : _transceivers) {
    if (transceiver == work) {
      return true;
    }
  }
  return false;
}

bool CableLight::isOn() const {
  return hasOneAt(DeviceWork::TAKING_IN) || hasOneAt(DeviceWork::GIVING_OUT) || hasOneAt(DeviceWork::COLLIDING);
}

int CableLight::color() const {
  return hasOneAt(DeviceWork::COLLIDING) ? DrawingColors::CLASHING : DrawingColors::INCOMING;
}

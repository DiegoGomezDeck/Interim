#include "doctest.h"

#include "room/CableLight.hpp"
#include "room/DrawingColors.hpp"


TEST_CASE("CableLight is on while any transceiver sends or receives, in one color, whichever Alto it is") {
  CableLight light(2);
  CHECK_FALSE(light.isOn());
  light.show(1, DeviceWork::GIVING_OUT);
  CHECK(light.isOn());
  CHECK(light.color() == DrawingColors::INCOMING);
  light.show(0, DeviceWork::TAKING_IN);
  light.show(1, DeviceWork::IDLE);
  CHECK(light.isOn());
  light.show(0, DeviceWork::IDLE);
  CHECK_FALSE(light.isOn());
}

TEST_CASE("CableLight has the color of a collision while any transceiver shows one, though another receives") {
  CableLight light(3);
  light.show(1, DeviceWork::COLLIDING);
  light.show(2, DeviceWork::TAKING_IN);
  CHECK(light.isOn());
  CHECK(light.color() == DrawingColors::CLASHING);
  light.show(1, DeviceWork::GIVING_OUT);
  CHECK(light.color() == DrawingColors::INCOMING);
}

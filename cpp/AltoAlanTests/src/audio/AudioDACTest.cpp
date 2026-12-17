#include "doctest.h"

#include "audio/AudioDAC.hpp"
#include "fakes/IOAreaFake.hpp"


TEST_CASE("AudioDAC passes reads and writes of the rest of the I/O area through to the devices it decorates") {
  const int            keyboardWord  = 0177034;
  const int            lastIOAddress = 0177777;
  const unsigned short keys          = 0123456;
  const unsigned short joystick      = 0054321;
  IOAreaFake           devices;
  AudioDAC             dac(&devices);
  dac.write(keyboardWord, keys);
  dac.write(lastIOAddress, joystick);
  CHECK(devices.read(keyboardWord) == keys);
  CHECK(dac.read(keyboardWord) == keys);
  CHECK(dac.read(lastIOAddress) == joystick);
}

#include "doctest.h"

#include "fakes/CycleClockFake.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/UtilityPortDeviceSpy.hpp"
#include "utilityport/UTILOUT.hpp"

#include <vector>


static const int UTILOUT_ADDRESS = 0177016;

TEST_CASE("UTILOUT latches each word stored at 177016B and shows it to the device plugged into the utility port, with the cycle of the store, and not to the devices it decorates (manual 5.4)") {
  const std::vector<unsigned short> words  = {0100, 0, 0177777, 0177777};
  const std::vector<long long>      cycles = {7, 7, 7, 20};
  const unsigned short              zero   = 0;
  IOAreaFake                        devices;
  CycleClockFake                    clock;
  UtilityPortDeviceSpy              device;
  UTILOUT                           utilout(&devices);
  utilout.plug(&device, &clock);
  clock.advance(7);
  utilout.write(UTILOUT_ADDRESS, 0100);
  utilout.write(UTILOUT_ADDRESS, 0);
  utilout.write(UTILOUT_ADDRESS, 0177777);
  clock.advance(13);
  utilout.write(UTILOUT_ADDRESS, 0177777);
  CHECK(device.words() == words);
  CHECK(device.cycles() == cycles);
  CHECK(devices.read(UTILOUT_ADDRESS) == zero);
}

TEST_CASE("UTILOUT with nothing plugged into the utility port drops the words stored in it") {
  const std::vector<unsigned short> words = {0};
  IOAreaFake                        devices;
  CycleClockFake                    clock;
  UtilityPortDeviceSpy              device;
  UTILOUT                           utilout(&devices);
  utilout.write(UTILOUT_ADDRESS, 0100);
  utilout.plug(&device, &clock);
  utilout.write(UTILOUT_ADDRESS, 0);
  CHECK(device.words() == words);
}

TEST_CASE("UTILOUT passes the reads, and the writes of the rest of the I/O area, to the devices it decorates: the latch is written only (217173G sh.12)") {
  const int            afterLatch   = 0177017;
  const int            keyboardWord = 0177034;
  const unsigned short keys         = 0123456;
  const unsigned short word         = 0054321;
  IOAreaFake           devices;
  CycleClockFake       clock;
  UtilityPortDeviceSpy device;
  UTILOUT              utilout(&devices);
  utilout.plug(&device, &clock);
  utilout.write(keyboardWord, keys);
  utilout.write(afterLatch, word);
  devices.write(UTILOUT_ADDRESS, word);
  CHECK(utilout.read(keyboardWord) == keys);
  CHECK(devices.read(afterLatch) == word);
  CHECK(utilout.read(UTILOUT_ADDRESS) == word);
  CHECK(device.words().empty());
}

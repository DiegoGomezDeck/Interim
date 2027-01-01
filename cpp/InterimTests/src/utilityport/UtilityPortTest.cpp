#include "doctest.h"

#include "fakes/CycleClockFake.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/UtilityPortDeviceSpy.hpp"
#include "utilityport/UtilityPort.hpp"

#include <vector>


static const int UTILOUT_ADDRESS = 0177016;

TEST_CASE("The utility port latches each word stored at 177016B and shows it to the device plugged into it, with the cycle of the store, and not to the devices it decorates (manual 5.4)") {
  const std::vector<unsigned short> words  = {0100, 0, 0177777, 0177777};
  const std::vector<long long>      cycles = {7, 7, 7, 20};
  const unsigned short              zero   = 0;
  IOAreaFake                        devices;
  CycleClockFake                    clock;
  UtilityPortDeviceSpy              device;
  UtilityPort                       port(&devices);
  port.plug(&device, &clock);
  clock.advance(7);
  port.write(UTILOUT_ADDRESS, 0100);
  port.write(UTILOUT_ADDRESS, 0);
  port.write(UTILOUT_ADDRESS, 0177777);
  clock.advance(13);
  port.write(UTILOUT_ADDRESS, 0177777);
  CHECK(device.words() == words);
  CHECK(device.cycles() == cycles);
  CHECK(devices.read(UTILOUT_ADDRESS) == zero);
}

TEST_CASE("The utility port with nothing plugged into it drops the words stored at 177016B") {
  const std::vector<unsigned short> words = {0};
  IOAreaFake                        devices;
  CycleClockFake                    clock;
  UtilityPortDeviceSpy              device;
  UtilityPort                       port(&devices);
  port.write(UTILOUT_ADDRESS, 0100);
  port.plug(&device, &clock);
  port.write(UTILOUT_ADDRESS, 0);
  CHECK(device.words() == words);
}

TEST_CASE("The utility port passes the reads, and the writes of the rest of the I/O area, to the devices it decorates: the latch is written only (217173G sh.12)") {
  const int            afterLatch   = 0177017;
  const int            keyboardWord = 0177034;
  const unsigned short keys         = 0123456;
  const unsigned short word         = 0054321;
  IOAreaFake           devices;
  CycleClockFake       clock;
  UtilityPortDeviceSpy device;
  UtilityPort          port(&devices);
  port.plug(&device, &clock);
  port.write(keyboardWord, keys);
  port.write(afterLatch, word);
  devices.write(UTILOUT_ADDRESS, word);
  CHECK(port.read(keyboardWord) == keys);
  CHECK(devices.read(afterLatch) == word);
  CHECK(port.read(UTILOUT_ADDRESS) == word);
  CHECK(device.words().empty());
}

TEST_CASE("The utility port reads at 177030B to 177033B the lines its device pulls to 0 together with those the mouse and the keyset pull, and nowhere else (manual 5.4.1)") {
  const int            beforeUTILIN = 0177027;
  const int            firstUTILIN  = 0177030;
  const int            lastUTILIN   = 0177033;
  const int            afterUTILIN  = 0177034;
  const unsigned short mouseDown    = 0177773;
  const unsigned short ready        = 0061777;
  const unsigned short both         = 0061773;
  IOAreaFake           devices;
  CycleClockFake       clock;
  UtilityPortDeviceSpy device;
  UtilityPort          port(&devices);
  port.plug(&device, &clock);
  device.drive(ready);
  for (int address = beforeUTILIN; address <= afterUTILIN; address++) {
    devices.write(address, mouseDown);
  }
  CHECK(port.read(beforeUTILIN) == mouseDown);
  CHECK(port.read(firstUTILIN) == both);
  CHECK(port.read(lastUTILIN) == both);
  CHECK(port.read(afterUTILIN) == mouseDown);
}

TEST_CASE("The utility port with nothing plugged into it leaves the lines of UTILIN to the mouse and the keyset") {
  const int            firstUTILIN = 0177030;
  const unsigned short mouseDown   = 0177773;
  IOAreaFake           devices;
  UtilityPort          port(&devices);
  devices.write(firstUTILIN, mouseDown);
  CHECK(port.read(firstUTILIN) == mouseDown);
}

TEST_CASE("The utility port asks its device for the lines of UTILIN with the cycle of the read") {
  const int            firstUTILIN = 0177030;
  const long long      read        = 7;
  IOAreaFake           devices;
  CycleClockFake       clock;
  UtilityPortDeviceSpy device;
  UtilityPort          port(&devices);
  port.plug(&device, &clock);
  clock.advance(7);
  port.read(firstUTILIN);
  CHECK(device.readCycle() == read);
}

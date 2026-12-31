#include "doctest.h"

#include "room/DrawingColors.hpp"
#include "room/HeldLights.hpp"


static const int FRAME = 98000;

static bool areOff(const AltoLights& lights) {
  for (int light = 0; light < AltoLights::COUNT; light++) {
    if (lights.work(light) != DeviceWork::IDLE) {
      return false;
    }
  }
  return true;
}

static AltoLights showing(int light, DeviceWork work) {
  AltoLights lights;
  lights.show(light, work);
  return lights;
}

static int framesUntilOff(int light) {
  HeldLights held;
  held.ran(showing(light, DeviceWork::TAKING_IN), FRAME);
  int frames = 0;
  while (held.lights().work(light) != DeviceWork::IDLE) {
    held.ran(AltoLights(), FRAME);
    frames++;
  }
  return frames;
}

TEST_CASE("HeldLights starts with every light off and tells when a light changes, and only then") {
  HeldLights held;
  CHECK(areOff(held.lights()));
  CHECK_FALSE(held.ran(AltoLights(), FRAME));
  CHECK(held.ran(showing(AltoLights::FIRST_DIABLO, DeviceWork::TAKING_IN), FRAME));
  CHECK_FALSE(held.ran(showing(AltoLights::FIRST_DIABLO, DeviceWork::TAKING_IN), FRAME));
  CHECK(held.ran(showing(AltoLights::FIRST_DIABLO, DeviceWork::GIVING_OUT), FRAME));
  CHECK(held.lights().color(AltoLights::FIRST_DIABLO) == DrawingColors::OUTGOING);
}

TEST_CASE("HeldLights keeps the light of a drive on long enough after its last word to be seen, a sixth of a second of the Alto, and that of a sound for longer, so its waves do not stop between two notes") {
  CHECK(framesUntilOff(AltoLights::FIRST_DIABLO) == 10);
  CHECK(framesUntilOff(AltoLights::FIRST_TRIDENT) == 10);
  CHECK(framesUntilOff(AltoLights::AUDIO_DAC) == 16);
  CHECK(framesUntilOff(AltoLights::LOUDSPEAKER) == 16);
}

TEST_CASE("HeldLights shows the volume of the last sound, not that of the silence after it") {
  HeldLights held;
  AltoLights soft = showing(AltoLights::AUDIO_DAC, DeviceWork::TAKING_IN);
  soft.showVolume(0.6);
  held.ran(soft, FRAME);
  held.ran(AltoLights(), FRAME);
  CHECK(held.lights().brightness(AltoLights::AUDIO_DAC) == 0.6);
  CHECK(held.lights().brightness(AltoLights::LOUDSPEAKER) == 1);
}

TEST_CASE("HeldLights turns every light off at once with the power of its Alto") {
  HeldLights held;
  held.ran(showing(AltoLights::LOUDSPEAKER, DeviceWork::TAKING_IN), FRAME);
  held.turnOff();
  CHECK(areOff(held.lights()));
  CHECK_FALSE(held.ran(AltoLights(), FRAME));
}

TEST_CASE("HeldLights keeps the light of the Dover on from one sheet to the next, a second of the Alto later, and turns it off after the last one") {
  const int  secondOfTheAlto = 5880000;
  HeldLights held;
  held.printed();
  CHECK(held.ran(AltoLights(), FRAME));
  CHECK(held.lights().color(AltoLights::DOVER) == DrawingColors::OUTGOING);
  CHECK_FALSE(held.ran(AltoLights(), secondOfTheAlto));
  held.printed();
  CHECK_FALSE(held.ran(AltoLights(), FRAME));
  CHECK(held.ran(AltoLights(), 2 * secondOfTheAlto));
  CHECK(areOff(held.lights()));
}

TEST_CASE("HeldLights forgets a sheet that came out just before the power went off") {
  HeldLights held;
  held.printed();
  held.turnOff();
  CHECK_FALSE(held.ran(AltoLights(), FRAME));
}

TEST_CASE("HeldLights keeps the light of the HyType on between two letters, and turns it off soon after the last one") {
  HeldLights held;
  held.typed();
  CHECK(held.ran(AltoLights(), FRAME));
  CHECK(held.lights().color(AltoLights::HYTYPE) == DrawingColors::OUTGOING);
  CHECK_FALSE(held.ran(AltoLights(), 5 * FRAME));
  CHECK(held.ran(AltoLights(), 15 * FRAME));
  CHECK(areOff(held.lights()));
}

TEST_CASE("HeldLights shows on the transceiver what its Alto sends, before what it receives, and turns off soon after") {
  HeldLights    held;
  CableActivity cable;
  cable.wordReceived();
  held.communicated(cable);
  CHECK(held.ran(AltoLights(), FRAME));
  CHECK(held.lights().color(AltoLights::TRANSCEIVER) == DrawingColors::INCOMING);
  cable.wordSent();
  held.communicated(cable);
  CHECK(held.ran(AltoLights(), FRAME));
  CHECK(held.lights().color(AltoLights::TRANSCEIVER) == DrawingColors::OUTGOING);
  CHECK(held.ran(AltoLights(), 10 * FRAME));
  CHECK(areOff(held.lights()));
}

TEST_CASE("HeldLights keeps the light of a collision on long enough to be seen, though the packet is sent again at once") {
  HeldLights    held;
  CableActivity clash;
  CableActivity again;
  clash.wordSent();
  clash.collided();
  again.wordSent();
  held.communicated(clash);
  CHECK(held.ran(AltoLights(), FRAME));
  CHECK(held.lights().color(AltoLights::TRANSCEIVER) == DrawingColors::CLASHING);
  held.communicated(again);
  CHECK_FALSE(held.ran(AltoLights(), FRAME));
  CHECK(held.lights().color(AltoLights::TRANSCEIVER) == DrawingColors::CLASHING);
  held.communicated(again);
  CHECK(held.ran(AltoLights(), 15 * FRAME));
  CHECK(held.lights().color(AltoLights::TRANSCEIVER) == DrawingColors::OUTGOING);
}

#include "doctest.h"

#include "audio/AudioDAC.hpp"
#include "disk/DiskRecord.hpp"
#include "fakes/AltoHardwareRig.hpp"
#include "fakes/AudioSinkSpy.hpp"
#include "fakes/DiskPackFake.hpp"
#include "fakes/NOPMicroInstructionMemoryFake.hpp"
#include "room/AltoLights.hpp"
#include "room/DrawingColors.hpp"


static bool areOff(const AltoLights& lights) {
  for (int light = 0; light < AltoLights::COUNT; light++) {
    if (lights.work(light) != DeviceWork::IDLE) {
      return false;
    }
  }
  return true;
}

TEST_CASE("AltoLights has a light for each device that shows its work, one for each Trident drive") {
  CHECK(AltoLights::indexOf(AltoDevice(DeviceKind::FIRST_DIABLO, "Diablo")) == AltoLights::FIRST_DIABLO);
  CHECK(AltoLights::indexOf(AltoDevice(DeviceKind::SECOND_DIABLO, "Second Diablo")) == AltoLights::SECOND_DIABLO);
  CHECK(AltoLights::indexOf(AltoDevice(DeviceKind::AUDIO_DAC, "Audio DAC")) == AltoLights::AUDIO_DAC);
  CHECK(AltoLights::indexOf(AltoDevice(DeviceKind::LOUDSPEAKER, "Loudspeaker")) == AltoLights::LOUDSPEAKER);
  CHECK(AltoLights::indexOf(AltoDevice(DeviceKind::TRIDENT_T80, "Trident T-80", 3)) == AltoLights::FIRST_TRIDENT + 3);
  CHECK(AltoLights::indexOf(AltoDevice(DeviceKind::DOVER, "Dover")) == AltoLights::DOVER);
}

TEST_CASE("AltoLights is light blue for what comes in, amber for what goes out and gray with nothing to do") {
  AltoLights lights;
  CHECK(lights.color(AltoLights::FIRST_DIABLO) == DrawingColors::LIGHT);
  lights.show(AltoLights::FIRST_DIABLO, DeviceWork::TAKING_IN);
  lights.show(AltoLights::SECOND_DIABLO, DeviceWork::GIVING_OUT);
  CHECK(lights.color(AltoLights::FIRST_DIABLO) == DrawingColors::INCOMING);
  CHECK(lights.color(AltoLights::SECOND_DIABLO) == DrawingColors::OUTGOING);
}

TEST_CASE("AltoLights shows a drive that writes, the DAC once its level moves, brighter the farther it moves, and the loudspeaker at each push") {
  const NOPMicroInstructionMemoryFake microcode;
  AltoHardwareRig                     rig(&microcode);
  AltoHardware                        alto = rig.alto();
  AltoHardwareActivity                activity(&alto);
  AudioSinkSpy                        speaker;
  DiskPackFake                        pack;
  AudioSink* const                    dac         = activity.counting(&speaker);
  AudioSink* const                    loudspeaker = activity.countingLoudspeaker(&speaker);
  CHECK(areOff(AltoLights::of(activity)));

  dac->writeSample(1, 0100000);
  CHECK(AltoLights::of(activity).work(AltoLights::AUDIO_DAC) == DeviceWork::IDLE);
  dac->writeSample(2, 0100100);
  const AltoLights soft = AltoLights::of(activity);
  CHECK(soft.work(AltoLights::AUDIO_DAC) == DeviceWork::TAKING_IN);
  dac->writeSample(3, 0160000);
  CHECK(AltoLights::of(activity).brightness(AltoLights::AUDIO_DAC) > soft.brightness(AltoLights::AUDIO_DAC));
  CHECK(AltoLights::of(activity).work(AltoLights::LOUDSPEAKER) == DeviceWork::IDLE);

  loudspeaker->writeSample(4, 0120000);
  CHECK(AltoLights::of(activity).work(AltoLights::LOUDSPEAKER) == DeviceWork::TAKING_IN);
  CHECK(speaker.samples().size() == 4);

  activity.counting(DiskUnit::DP1, &pack)->write(0, 0, 0, DiskRecord::DATA, 0, 1);
  CHECK(AltoLights::of(activity).work(AltoLights::SECOND_DIABLO) == DeviceWork::GIVING_OUT);
  CHECK(AltoLights::of(activity).work(AltoLights::FIRST_DIABLO) == DeviceWork::IDLE);

  activity.startFrame();
  CHECK(areOff(AltoLights::of(activity)));
}

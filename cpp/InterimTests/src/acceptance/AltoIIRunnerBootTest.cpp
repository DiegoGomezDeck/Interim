#include "doctest.h"

#include "AltoIIRunner.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIHashes.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "disk/DiskUnit.hpp"
#include "display/DisplayController.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/AltoII.hpp"


TEST_SUITE_BEGIN("acceptance");

static const int FIELD_CYCLES = (int) DisplayController::FIELD_CYCLES;

TEST_CASE("AltoIIRunner boots xmsmall.dsk with the real PROMs to the Alto Executive with no halt: in frame 613, the first past 60000000 microcycles, the FrameBuffer equals ContrAlto 2's at 60000000, banner, prompt and cursor, as the display acceptance test" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk"))) {
  const long long           executiveCycle = 60000000;
  const int                 frames         = (int) (executiveCycle / FIELD_CYCLES) + 1;
  const unsigned int        contrAltoFrame = 0xF18CF414u;
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner              runner(&alto);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  for (int frame = 0; frame < frames; frame++) {
    runner.run(FIELD_CYCLES);
  }
  CHECK(!runner.isHalted());
  CHECK(runner.haltReason() == "");
  CHECK(runner.cycles() == (long long) frames * FIELD_CYCLES);
  CHECK(AltoIIHashes::frame(alto.frameBuffer()) == contrAltoFrame);
}

TEST_SUITE_END();

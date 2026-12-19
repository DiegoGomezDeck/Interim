#include "doctest.h"

#include "AltoIIRunner.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "system/AltoII.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "timing/AltoTiming.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const int FIELD_CYCLES = (int) AltoTiming::FIELD_CYCLES;

TEST_CASE("AltoIIRunner boots xmsmall.dsk with the real PROMs to the Alto Executive with no halt: in frame 613, the first past 60000000 microcycles, the FrameBuffer shows the Executive's banner in Gacha12, \"Alto Executive/12\", as the display acceptance test" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk") || !AltoFonts::present())) {
  const long long           executiveCycle = 60000000;
  const int                 frames         = (int) (executiveCycle / FIELD_CYCLES) + 1;
  const ALFont              gacha12        = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const PROMImageFiles      proms(AltoIIPROMs::folder());
  const MicroInstructionROM rom(&proms);
  const ConstantROM         constants(&proms);
  const NewDispatchPROMFile dispatch;
  DiskPackFile              pack(AltoIIDisks::path("xmsmall.dsk"));
  InputDevices              devices;
  AudioDAC                  dac(&devices);
  XMMainMemory              mainMemory(&dac);
  AltoII                    alto(&rom, &constants, &mainMemory, &ALTO_II_XM, &ONE_K_RAM, AltoII::DEFAULT_HOST_ADDRESS);
  AltoIIRunner              runner(&alto);
  alto.configureDispatchPROM(dispatch.prom());
  alto.loadPack(DiskUnit::DP0, &pack);
  for (int frame = 0; frame < frames; frame++) {
    runner.run(FIELD_CYCLES);
  }
  CHECK(!runner.isHalted());
  CHECK(runner.haltReason() == "");
  CHECK(runner.cycles() == (long long) frames * FIELD_CYCLES);
  CHECK(ScreenText(alto.frameBuffer(), gacha12).shows("Alto Executive/12"));
}

TEST_SUITE_END();

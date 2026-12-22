#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "system/Alto.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"
#include "timing/AltoTiming.hpp"


TEST_SUITE_BEGIN("acceptance");

static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

static const int FIELD_CYCLES = (int) AltoTiming::FIELD_CYCLES;

TEST_CASE("Alto II XM runs xmsmall.dsk with the real PROMs to the Alto Executive with no halt: in frame 613, the first past 60000000 microcycles, the FrameBuffer shows the Executive's banner in Gacha12, \"Alto Executive/12\", as the display acceptance test" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk") || !AltoFonts::present())) {
  const long long      executiveCycle = 60000000;
  const int            frames         = (int) (executiveCycle / FIELD_CYCLES) + 1;
  const ALFont         gacha12        = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const ROMFolderPROMs proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder());
  DiskPackFile         pack(AltoIIDisks::path("xmsmall.dsk"));
  Alto                 alto(&proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::NONE);
  alto.loadPack(DiskUnit::DP0, &pack);
  for (int frame = 0; frame < frames; frame++) {
    alto.run(FIELD_CYCLES);
  }
  CHECK(!alto.isHalted());
  CHECK(alto.haltReason() == "");
  CHECK(alto.cycles() == (long long) frames * FIELD_CYCLES);
  CHECK(ScreenText(alto.frameBuffer(), gacha12).shows("Alto Executive/12"));
}

TEST_SUITE_END();

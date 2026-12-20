#include "doctest.h"

#include "acceptance/AltoIIDiagnosticRun.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "files/DiskPackFile.hpp"
#include "files/TridentPackFile.hpp"
#include "input/AltoKey.hpp"
#include "screen/ALFont.hpp"
#include "screen/ScreenText.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool SPRUCE_SKIPPED = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("spruce-server.dsk") || !AltoIIDisks::tridentPresent("spruce-server.dsk300") ||
                                   !LongAcceptanceTests::requested();

static ALFont sysFontOf(const std::string& diskPath) {
  const DiskPackFile pack(diskPath);
  return ALFont(PackFileWords::of(pack, "SysFont.Al"));
}

TEST_CASE("Spruce, typed at the Executive of spruce-server.dsk from microcycle 300000000 with spruce-server.dsk300 in Trident drive 0, shows its banner \"Spruce Server 11.2\" by 320000000 and is back at the Executive by 500000000, as on ContrAlto 2 e3681fb, which does not wait for jobs either; read in the Executive's SysFont.Al of spruce-server.dsk; written to build/InterimTests/spruce-t300.png" * doctest::skip(SPRUCE_SKIPPED)) {
  const long long     sprucedCycle = 300000000LL;
  const long long     bannerCycle  = 320000000LL;
  const long long     backCycle    = 500000000LL;
  const ALFont        sysFont      = sysFontOf(AltoIIDisks::goodDiabloPath("spruce-server.dsk"));
  TridentPackFile     pack(AltoIIDisks::tridentPath("spruce-server.dsk300"));
  AltoIIDiagnosticRun run(AltoIIDisks::goodDiabloPath("spruce-server.dsk"), backCycle);
  run.loadTridentPack(0, &pack);
  run.typeAt(sprucedCycle, { AltoKey::S, AltoKey::P, AltoKey::R, AltoKey::U, AltoKey::C, AltoKey::E, AltoKey::RETURN });
  run.runUntil(bannerCycle);
  CHECK(ScreenText(run.frameBuffer(), sysFont).shows("Spruce Server 11.2"));
  run.runUntil(backCycle);
  const std::string png = run.writeScreen("spruce-t300.png");
  MESSAGE("Spruce's screen is in " << png);
  CHECK(ScreenText(run.frameBuffer(), sysFont).shows("Executive"));
}

TEST_SUITE_END();

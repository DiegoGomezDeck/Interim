#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDiagnosticRun.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "input/AltoKey.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"

#include <filesystem>
#include <vector>


static const bool WITHOUT_DIAG    = !AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk") || !AltoFonts::present();
static const int  EXECUTIVE_CYCLE = 75000000;

TEST_CASE("DMT, the Xerox main memory and control RAM diagnostic, booted from diag.dsk with \"bootfrom dmt.boot\" typed at the Executive from microcycle 75000000, holding S from 200000000 shows by 210000000, white on black in Gacha10, under its banner and \"Pass    14\" its own verdict: \"0 Bad main memory chips\" and \"0 Bad control memory chips\" (dmt.tty 3.1; Alto User's Primer: the second and third lines should begin with 0); written to build/AltoAlanTests/dmt-statistics.png" * doctest::skip(WITHOUT_DIAG)) {
  const int           holdSCycle      = 200000000;
  const int           statisticsCycle = 210000000;
  const ALFont        gacha10         = ALFontFile::read(AltoFonts::gacha10());
  AltoIIDiagnosticRun run("diag.dsk", statisticsCycle);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::B, AltoKey::O, AltoKey::O, AltoKey::T, AltoKey::F, AltoKey::R, AltoKey::O, AltoKey::M, AltoKey::SPACE,
                                AltoKey::D, AltoKey::M, AltoKey::T, AltoKey::PERIOD, AltoKey::B, AltoKey::O, AltoKey::O, AltoKey::T, AltoKey::RETURN });
  run.runUntil(holdSCycle);
  run.devices().keyDown(AltoKey::S);
  run.runUntil(statisticsCycle);
  const std::string png = run.writeScreen("dmt-statistics.png");
  MESSAGE("DMT's statistics are in " << png);
  const ScreenText screen(run.frameBuffer(), gacha10);
  CHECK(screen.showsInverse("DMT of the Pioneer 11 Saturn encounter, AltoII    42, XM 256K, 1K Ram"));
  CHECK(screen.showsInverse("Pass    14, testing  17005 to 176777 in bank     0"));
  CHECK(screen.showsInverse("0 Bad main memory chips"));
  CHECK(screen.showsInverse("0 Bad control memory chips"));
  CHECK(std::filesystem::is_regular_file(png));
}

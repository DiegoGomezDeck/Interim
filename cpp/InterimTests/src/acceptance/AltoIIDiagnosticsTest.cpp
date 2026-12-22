#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDiagnosticRun.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/WrittenMicrocode.hpp"
#include "display/FrameBuffer.hpp"
#include "fakes/TridentBoard.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"

#include <filesystem>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_DIAG    = !AltoIIPROMs::present() || !AltoIIDisks::present("diag.dsk") || !AltoFonts::present();
static const bool LONG_SKIPPED    = WITHOUT_DIAG || !LongAcceptanceTests::requested();
static const int  EXECUTIVE_CYCLE = 75000000;

TEST_CASE("Xerox diagnostics on diag.dsk: the runs of about a billion microcycles or more, MADTEST and BFSTest, run only when INTERIM_LONG_TESTS is set") {
  if (!LongAcceptanceTests::requested()) {
    MESSAGE("MADTEST and BFSTest are skipped: set " << std::string(LongAcceptanceTests::VARIABLE) << " to run them");
  }
}

TEST_CASE("DMT, the Xerox main memory and control RAM diagnostic, booted from diag.dsk with \"bootfrom dmt.boot\" typed at the Executive from microcycle 75000000, holding S from 208000000 shows by 218000000, white on black in Gacha10, under its banner and \"Pass    14\" its own verdict: \"0 Bad main memory chips\" and \"0 Bad control memory chips\" (dmt.tty 3.1; Alto User's Primer: the second and third lines should begin with 0), a verdict on the control RAM it wrote with WRTRAM and read back with RDRAM, each stopping the system clock for one cycle (manual 8.8 caveat 1); written to build/InterimTests/dmt-statistics.png" * doctest::skip(WITHOUT_DIAG)) {
  const int           holdSCycle      = 208000000;
  const int           statisticsCycle = 218000000;
  const ALFont        gacha10         = ALFontFile::read(AltoFonts::gacha10());
  AltoIIDiagnosticRun run(AltoIIDisks::path("diag.dsk"), statisticsCycle, TridentBoard::NONE);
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
  CHECK(WrittenMicrocode::writtenWords(run.controlRAM()) > 0);
  CHECK(std::filesystem::is_regular_file(png));
}

static int blackPixelsBetween(const FrameBuffer& frame, int top, int bottom) {
  int black = 0;
  for (int y = top; y < bottom; y++) {
    for (int x = 0; x < FrameBuffer::WIDTH; x++) {
      black += frame.isBlack(x, y) ? 1 : 0;
    }
  }
  return black;
}

TEST_CASE("MADTEST, the Xerox Microcode Alto Diagnostic, typed at the Executive of diag.dsk from microcycle 75000000, counts its own passes at the top of the screen in Gacha12: \"0 passes\" at 1200000000, \"1 pass\" at 1600000000, and shows no error in the band where it reports them, a third of the way down the screen (Alto User's Primer, Checking out your machine), after testing the control RAM and the microcode it loads there with WRTRAM and RDRAM, each stopping the system clock for one cycle (manual 8.8 caveat 1); written to build/InterimTests/madtest.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int           noPassCycle  = 1200000000;
  const int           onePassCycle = 1600000000;
  const int           errorsTop    = 136;
  const int           errorsBottom = 290;
  const ALFont        gacha12      = ALFontFile::read(AltoFonts::gacha12VeryThin());
  AltoIIDiagnosticRun run(AltoIIDisks::path("diag.dsk"), onePassCycle, TridentBoard::NONE);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::M, AltoKey::A, AltoKey::D, AltoKey::T, AltoKey::E, AltoKey::S, AltoKey::T, AltoKey::RETURN });
  run.runUntil(noPassCycle);
  CHECK(ScreenText(run.frameBuffer(), gacha12).shows("MAD error summary Alto 42#, 0 passes"));
  run.runUntil(onePassCycle);
  const std::string png = run.writeScreen("madtest.png");
  MESSAGE("MADTEST's screen after one pass is in " << png);
  const ScreenText screen(run.frameBuffer(), gacha12);
  CHECK(screen.shows("MadTest of May 22, 1979"));
  CHECK(screen.shows("MAD error summary Alto 42#, 1 pass"));
  CHECK(blackPixelsBetween(run.frameBuffer(), errorsTop, errorsBottom) == 0);
  CHECK(WrittenMicrocode::writtenWords(run.controlRAM()) > 0);
  CHECK(std::filesystem::is_regular_file(png));
}

TEST_CASE("MADTEST, the Xerox Microcode Alto Diagnostic, typed at the Executive of diag.dsk from microcycle 75000000, finds by 400000000 that the Alto II XM dispatches from the old ACSOURCE PROM, the 2KCTL.U3 of its 2K control board (CM-54), and says so in Gacha12 under its error summary: \"ACSOURCE ROM is old\", where with ACSOURCE.NEW, the Alto I DP14 that ContrAlto 2 loads, it says \"ACSOURCE ROM is new\"; written to build/InterimTests/madtest-acsource.png" * doctest::skip(WITHOUT_DIAG) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int           acsourceCycle = 400000000;
  const ALFont        gacha12       = ALFontFile::read(AltoFonts::gacha12VeryThin());
  AltoIIDiagnosticRun run(AltoIIDisks::path("diag.dsk"), acsourceCycle, TridentBoard::NONE);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::M, AltoKey::A, AltoKey::D, AltoKey::T, AltoKey::E, AltoKey::S, AltoKey::T, AltoKey::RETURN });
  run.runUntil(acsourceCycle);
  const std::string png = run.writeScreen("madtest-acsource.png");
  MESSAGE("MADTEST's screen with the ACSOURCE PROM it found is in " << png);
  const ScreenText screen(run.frameBuffer(), gacha12);
  CHECK(screen.shows("MadTest of May 22, 1979"));
  CHECK(screen.shows("ACSOURCE ROM is old"));
  CHECK(!screen.shows("ACSOURCE ROM is new"));
  CHECK(std::filesystem::is_regular_file(png));
}

static void clickRed(AltoIIDiagnosticRun& run, int cycle) {
  const int clickCycles = 50000;
  run.runUntil(cycle);
  run.devices().mouseButtonDown(MouseButton::RED);
  run.runUntil(cycle + clickCycles);
  run.devices().mouseButtonUp(MouseButton::RED);
}

TEST_CASE("DiEx, the Xerox Diablo disk exerciser, typed at the Executive of diag.dsk from microcycle 75000000 with writing left disabled, reads the whole pack once after a RED click on 'Do Test' at 260000000, each RED click held 50000 microcycles, since DiEx suspends the test when the button is still down as testing starts; a RED click on 'List E.T.' at 490000000 lists its error table, and by 520000000 it prints its own verdict in its system font, after the bits it read: \" during 1 \\\"test\\\" of the disk.  No errors found.\" (Alto User's Primer, The disk drive; DIEX.DM, ListET); written to build/InterimTests/diex.png" * doctest::skip(WITHOUT_DIAG) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int           keepWritingDisabledCycle = 180000000;
  const int           pointAtDoTestCycle       = 250000000;
  const int           doTestCycle              = 260000000;
  const int           pointAtListETCycle       = 480000000;
  const int           listETCycle              = 490000000;
  const int           verdictCycle             = 520000000;
  const int           doTestX                  = 430;
  const int           menuY                    = 72;
  const int           listETX                  = 330;
  const ALFont        sysFont                  = ALFontFile::read(AltoFonts::diExSysFont());
  AltoIIDiagnosticRun run(AltoIIDisks::path("diag.dsk"), verdictCycle, TridentBoard::NONE);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::D, AltoKey::I, AltoKey::E, AltoKey::X, AltoKey::RETURN });
  run.typeAt(keepWritingDisabledCycle, { AltoKey::SPACE });
  run.runUntil(pointAtDoTestCycle);
  run.moveMouse(doTestX, menuY);
  clickRed(run, doTestCycle);
  run.runUntil(pointAtListETCycle);
  CHECK(ScreenText(run.frameBuffer(), sysFont).shows("Testing ..... Done"));
  run.moveMouse(listETX - doTestX, 0);
  clickRed(run, listETCycle);
  run.runUntil(verdictCycle);
  const std::string png = run.writeScreen("diex.png");
  MESSAGE("DiEx's error table is in " << png);
  const ScreenText screen(run.frameBuffer(), sysFont);
  CHECK(screen.shows("Writing Disabled."));
  CHECK(screen.shows("Summary of errors found while running Drive #0"));
  CHECK(screen.shows(" during 1 \"test\" of the disk.  No errors found."));
  CHECK(std::filesystem::is_regular_file(png));
}

TEST_CASE("BFSTest, the Xerox Basic File System test, typed at the Executive of diag.dsk from microcycle 75000000, answered Y to use DP0 at 380000000, N to erase it at 420000000 and 1 pass at 460000000, exercises the file system for one pass and by 1000000000 prints its own verdict in Gacha10: \"There were 0 errors.\" (bfs.tty 11: Exercise; a reduced form of its acceptance test, which asks for 100 Certify passes, Erase and 10 Exercise passes); written to build/InterimTests/bfstest.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int           useDP0Cycle  = 380000000;
  const int           noEraseCycle = 420000000;
  const int           passesCycle  = 460000000;
  const int           verdictCycle = 1000000000;
  const ALFont        gacha10      = ALFontFile::read(AltoFonts::gacha10());
  AltoIIDiagnosticRun run(AltoIIDisks::path("diag.dsk"), verdictCycle, TridentBoard::NONE);
  run.typeAt(EXECUTIVE_CYCLE, { AltoKey::B, AltoKey::F, AltoKey::S, AltoKey::T, AltoKey::E, AltoKey::S, AltoKey::T, AltoKey::RETURN });
  run.typeAt(useDP0Cycle, { AltoKey::Y });
  run.typeAt(noEraseCycle, { AltoKey::N });
  run.typeAt(passesCycle, { AltoKey::DIGIT_1, AltoKey::RETURN });
  run.runUntil(verdictCycle);
  const std::string png = run.writeScreen("bfstest.png");
  MESSAGE("BFSTest's screen after one Exercise pass is in " << png);
  const ScreenText screen(run.frameBuffer(), gacha10);
  CHECK(screen.showsInverse("BFSTest of December 31, 1979"));
  CHECK(screen.shows("How many passes? 1"));
  CHECK(screen.shows("DP0, pass 1:"));
  CHECK(screen.shows("There were 0 errors."));
  CHECK(std::filesystem::is_regular_file(png));
}

TEST_SUITE_END();

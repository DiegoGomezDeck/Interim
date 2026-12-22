#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDiagnosticRun.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "disk/PackGeometry.hpp"
#include "files/DiskPackFile.hpp"
#include "files/TridentPackFile.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "system/AltoBoards.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool WITHOUT_IFS    = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("IFS.dsk");
static const bool IFS_SKIPPED    = WITHOUT_IFS || !LongAcceptanceTests::requested();
static const bool SPRUCE_SKIPPED = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("spruce-server.dsk") || !AltoIIDisks::tridentPresent("spruce-server.dsk300") ||
                                   !LongAcceptanceTests::requested();
static const bool TRIEX_SKIPPED  = IFS_SKIPPED || !AltoIIDisks::present("diag.dsk") || !AltoFonts::present();
static const int  TFU_CYCLE      = 100000000;
static const int  CONFIRM_CYCLE  = 200000000;

static ALFont sysFontOf(const std::string& diskPath) {
  const DiskPackFile pack(diskPath);
  return ALFont(PackFileWords::of(pack, "SysFont.Al"));
}

TEST_CASE("TFU CERTIFY 1, typed at the Executive of IFS.dsk from microcycle 100000000 and confirmed with OK at 200000000, certifies a blank T-80 pack in Trident drive 0 by 1600000000: it shows \"Pass 1\" and no \"Unrecoverable disk error\" (tfs.tty TFU CERTIFY; TfuCertify.bcpl SweepDiskErr); TFU ERASE at 1600000000, confirmed at 1800000000, makes a file system TFU DIRECTORY at 2600000000 lists by 3000000000 with its DiskDescriptor and no unrecoverable transfer (tfs.tty TFU ERASE, TFU DIRECTORY), all read in the Executive's SysFont.Al of IFS.dsk; written to build/InterimTests/tfu-certify-t80.png and tfu-directory-t80.png" * doctest::skip(IFS_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const long long     certifiedCycle = 1600000000LL;
  const long long     okEraseCycle   = 1800000000LL;
  const long long     directoryCycle = 2600000000LL;
  const long long     listedCycle    = 3000000000LL;
  const ALFont        sysFont        = sysFontOf(AltoIIDisks::goodDiabloPath("IFS.dsk"));
  TridentPackFile     pack(PackGeometry::T80);
  AltoIIDiagnosticRun run(AltoIIDisks::goodDiabloPath("IFS.dsk"), listedCycle, AltoBoards::withTrident());
  run.loadTridentPack(0, &pack);
  run.typeAt(TFU_CYCLE, { AltoKey::T, AltoKey::F, AltoKey::U, AltoKey::SPACE, AltoKey::C, AltoKey::E, AltoKey::R, AltoKey::T, AltoKey::I, AltoKey::F, AltoKey::Y,
                          AltoKey::SPACE, AltoKey::DIGIT_1, AltoKey::RETURN });
  run.typeAt(CONFIRM_CYCLE, { AltoKey::O, AltoKey::K });
  run.runUntil(certifiedCycle);
  const std::string certifyPng = run.writeScreen("tfu-certify-t80.png");
  MESSAGE("TFU CERTIFY's screen is in " << certifyPng);
  const ScreenText certified(run.frameBuffer(), sysFont);
  CHECK(certified.shows("Pass 1"));
  CHECK_FALSE(certified.shows("Unrecoverable disk error"));
  run.typeAt(certifiedCycle, { AltoKey::T, AltoKey::F, AltoKey::U, AltoKey::SPACE, AltoKey::E, AltoKey::R, AltoKey::A, AltoKey::S, AltoKey::E, AltoKey::RETURN });
  run.typeAt(okEraseCycle, { AltoKey::O, AltoKey::K });
  run.typeAt(directoryCycle, { AltoKey::T, AltoKey::F, AltoKey::U, AltoKey::SPACE, AltoKey::D, AltoKey::I, AltoKey::R, AltoKey::E, AltoKey::C, AltoKey::T, AltoKey::O,
                                     AltoKey::R, AltoKey::Y, AltoKey::RETURN });
  run.runUntil(listedCycle);
  const std::string directoryPng = run.writeScreen("tfu-directory-t80.png");
  MESSAGE("TFU DIRECTORY's screen is in " << directoryPng);
  const ScreenText listed(run.frameBuffer(), sysFont);
  CHECK(listed.shows("DiskDescriptor."));
  CHECK(listed.shows("Restores: 0, Unrecoverable: 0"));
  CHECK(std::filesystem::is_regular_file(directoryPng));
}

TEST_CASE("TFU CERTIFY 1, typed at the Executive of IFS.dsk from microcycle 100000000 and confirmed with OK at 200000000, certifies a blank T-300 pack in Trident drive 0 by 4500000000, as ContrAlto 2 e3681fb does by 4000000000: it shows \"Pass 1\", no \"Unrecoverable disk error\" and the Executive back (tfs.tty TFU CERTIFY; TfuCertify.bcpl SweepDiskErr), read in the Executive's SysFont.Al of IFS.dsk; written to build/InterimTests/tfu-certify-t300.png" * doctest::skip(IFS_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const long long     certifiedCycle = 4500000000LL;
  const ALFont        sysFont        = sysFontOf(AltoIIDisks::goodDiabloPath("IFS.dsk"));
  TridentPackFile     pack(PackGeometry::T300);
  AltoIIDiagnosticRun run(AltoIIDisks::goodDiabloPath("IFS.dsk"), certifiedCycle, AltoBoards::withTrident());
  run.loadTridentPack(0, &pack);
  run.typeAt(TFU_CYCLE, { AltoKey::T, AltoKey::F, AltoKey::U, AltoKey::SPACE, AltoKey::C, AltoKey::E, AltoKey::R, AltoKey::T, AltoKey::I, AltoKey::F, AltoKey::Y,
                          AltoKey::SPACE, AltoKey::DIGIT_1, AltoKey::RETURN });
  run.typeAt(CONFIRM_CYCLE, { AltoKey::O, AltoKey::K });
  run.runUntil(certifiedCycle);
  const std::string png = run.writeScreen("tfu-certify-t300.png");
  MESSAGE("TFU CERTIFY's screen is in " << png);
  const ScreenText certified(run.frameBuffer(), sysFont);
  CHECK(certified.shows("Pass 1"));
  CHECK_FALSE(certified.shows("Unrecoverable disk error"));
  CHECK(certified.shows("Executive"));
}

static void clickRed(AltoIIDiagnosticRun& run, long long cycle) {
  const long long clickCycles = 2000000;
  run.runUntil(cycle);
  run.devices().mouseButtonDown(MouseButton::RED);
  run.runUntil(cycle + clickCycles);
  run.devices().mouseButtonUp(MouseButton::RED);
}

TEST_CASE("TriEx, the Trident disk exerciser, typed at the Executive of diag.dsk from microcycle 80000000 with writing left disabled, reads a T-80 pack TFU CERTIFY 1 of IFS.dsk certified by 1600000000 once after two RED clicks on 'Do Test', pointed at 300000000, at 310000000 and 400000000; a RED click on 'List E.T.', pointed at 2050000000, at 2060000000 lists its error table, and by 2600000000 it prints its own verdict: \"No errors found.\", where ContrAlto 2 e3681fb reports Header Status 000000 errors from track 4 on (TRIEX 4.1 ListET); written to build/InterimTests/triex-t80.png" * doctest::skip(TRIEX_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const long long certifiedCycle = 1600000000LL;
  const long long triExCycle     = 80000000LL;
  const long long pointAtDoTest  = 300000000LL;
  const long long doTestCycle    = 310000000LL;
  const long long confirmCycle   = 400000000LL;
  const long long pointAtListET  = 2050000000LL;
  const long long listETCycle    = 2060000000LL;
  const long long verdictCycle   = 2600000000LL;
  const int       doTestX        = 430;
  const int       menuY          = 72;
  const int       listETX        = 335;
  TridentPackFile pack(PackGeometry::T80);
  {
    AltoIIDiagnosticRun certify(AltoIIDisks::goodDiabloPath("IFS.dsk"), certifiedCycle, AltoBoards::withTrident());
    certify.loadTridentPack(0, &pack);
    certify.typeAt(TFU_CYCLE, { AltoKey::T, AltoKey::F, AltoKey::U, AltoKey::SPACE, AltoKey::C, AltoKey::E, AltoKey::R, AltoKey::T, AltoKey::I, AltoKey::F,
                                AltoKey::Y, AltoKey::SPACE, AltoKey::DIGIT_1, AltoKey::RETURN });
    certify.typeAt(CONFIRM_CYCLE, { AltoKey::O, AltoKey::K });
    certify.runUntil(certifiedCycle);
  }
  const ALFont        sysFont = ALFontFile::read(AltoFonts::diExSysFont());
  AltoIIDiagnosticRun run(AltoIIDisks::path("diag.dsk"), verdictCycle, AltoBoards::withTrident());
  run.loadTridentPack(0, &pack);
  run.typeAt(triExCycle, { AltoKey::T, AltoKey::R, AltoKey::I, AltoKey::E, AltoKey::X, AltoKey::RETURN });
  run.runUntil(pointAtDoTest);
  run.moveMouse(doTestX, menuY);
  clickRed(run, doTestCycle);
  clickRed(run, confirmCycle);
  run.runUntil(pointAtListET);
  CHECK(ScreenText(run.frameBuffer(), sysFont).shows("Testing ..... Done"));
  run.moveMouse(listETX - doTestX, 0);
  clickRed(run, listETCycle);
  run.runUntil(verdictCycle);
  const std::string png = run.writeScreen("triex-t80.png");
  MESSAGE("TriEx's error table is in " << png);
  const ScreenText screen(run.frameBuffer(), sysFont);
  CHECK(screen.shows("Writing Disabled."));
  CHECK(screen.shows("during 1 \"test\" of the disk.  No errors found."));
  CHECK_FALSE(screen.shows("Header Status"));
}

TEST_CASE("Spruce, typed at the Executive of spruce-server.dsk from microcycle 300000000 with spruce-server.dsk300 in Trident drive 0, shows its banner \"Spruce Server 11.2\" by 320000000 and is back at the Executive by 500000000, as on ContrAlto 2 e3681fb, which does not wait for jobs either; read in the Executive's SysFont.Al of spruce-server.dsk; written to build/InterimTests/spruce-t300.png" * doctest::skip(SPRUCE_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const long long     sprucedCycle = 300000000LL;
  const long long     bannerCycle  = 320000000LL;
  const long long     backCycle    = 500000000LL;
  const ALFont        sysFont      = sysFontOf(AltoIIDisks::goodDiabloPath("spruce-server.dsk"));
  TridentPackFile     pack(AltoIIDisks::tridentPath("spruce-server.dsk300"));
  AltoIIDiagnosticRun run(AltoIIDisks::goodDiabloPath("spruce-server.dsk"), backCycle, AltoBoards::withTrident());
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

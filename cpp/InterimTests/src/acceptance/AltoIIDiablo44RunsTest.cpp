#include "doctest.h"

#include "RunCatalogue.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "files/RunFolderFiles.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"
#include "system/Alto.hpp"

#include <filesystem>
#include <map>
#include <memory>
#include <set>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static std::string restrictedFolder() {
  return InterimResources::folder() + "/restricted";
}

static std::string webRunFolder() {
  return (std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "Emscripten" / "InterimAppEmscripten" / "html" / "runs").string();
}

static bool isDiablo44Pack(const std::string& pack) {
  const std::string suffix = ".dsk44";
  return pack.size() > suffix.size() && pack.compare(pack.size() - suffix.size(), suffix.size(), suffix) == 0;
}

static bool hasPacks(const Run& run) {
  return std::filesystem::is_regular_file(run.drive0In(restrictedFolder())) && (run.drive1().empty() || std::filesystem::is_regular_file(run.drive1In(restrictedFolder())));
}

static const std::map<std::string, std::string> BANNERS = {
  {"alto-boots.json", "Alto Executive/12"},
  {"diablo44-blank.json", "Alto Executive/12"},
  {"gateway.json", "Alto Executive/12"},
  {"netboot-games.json", "Alto Executive/12"},
  {"st76-boots.json", "Alto Executive/12"},
  {"mesa5.json", "Alto Executive/11"},
  {"mesa6.json", "Alto Executive/12"},
  {"xmst76.json", "Alto Executive/12"},
  {"st80-dec80.json", ""}
};

static const std::set<std::string> GACHA_10_SCREENS = {"mesa5.json", "mesa6.json", "xmst76.json"};

static int blackPixelsBetween(const FrameBuffer& frame, int top, int bottom) {
  int black = 0;
  for (int y = top; y < bottom; y++) {
    for (int x = 0; x < FrameBuffer::WIDTH; x++) {
      black += frame.isBlack(x, y) ? 1 : 0;
    }
  }
  return black;
}

TEST_CASE("Every web run that boots a Diablo 44 pack, alto-boots, diablo44-blank, gateway, netboot-games, st76-boots, mesa5, mesa6, xmst76 and st80-dec80, boots its Alto II XM with its control RAM and its packs to the Alto Executive with no halt: by 200000000 microcycles its banner shows in the font of its pack, Gacha12 or Gacha10, \"Alto Executive/12\" or \"/11\", but for st80-dec80, whose pack's system font the tests do not have, which shows ink in the banner's band; each screen written to build/InterimTests/diablo44-<run>.png" * doctest::skip(!AltoIIPROMs::present() || !AltoFonts::present()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const int             bootCycles   = 200000000;
  const int             bannerTop    = 80;
  const int             bannerBottom = 120;
  const ALFont          gacha10      = ALFontFile::read(AltoFonts::gacha10());
  const ALFont          gacha12      = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const RunFolderFiles  folder(webRunFolder());
  const RunCatalogue    catalogue(&folder);
  std::set<std::string> booted;
  for (int index = 0; index < catalogue.size(); index++) {
    const Run& run = catalogue.run(index);
    if (!isDiablo44Pack(run.drive0()) || !hasPacks(run)) {
      continue;
    }
    INFO(run.file());
    const AltoSystem&             system = SystemName::named(run.systemName());
    const ROMFolderPROMs          proms(restrictedFolder() + "/contralto2/ROM", system.promFolder());
    DiskPackFile                  pack0(run.drive0In(restrictedFolder()));
    std::unique_ptr<DiskPackFile> pack1(run.drive1().empty() ? nullptr : new DiskPackFile(run.drive1In(restrictedFolder())));
    Alto                          alto(&proms, &system, &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), run.hasTridentBoard());
    alto.loadPack(DiskUnit::DP0, &pack0);
    if (pack1) {
      alto.loadPack(DiskUnit::DP1, pack1.get());
    }
    alto.run(bootCycles);
    FrameBufferPNGFile::write(InterimOutputs::path("diablo44-" + run.file().substr(0, run.file().size() - 5) + ".png"), alto.frameBuffer());
    CHECK(!alto.isHalted());
    REQUIRE(BANNERS.count(run.file()) == 1);
    const std::string& banner = BANNERS.at(run.file());
    if (banner.empty()) {
      CHECK(blackPixelsBetween(alto.frameBuffer(), bannerTop, bannerBottom) > 0);
    }
    else {
      CHECK(ScreenText(alto.frameBuffer(), GACHA_10_SCREENS.count(run.file()) > 0 ? gacha10 : gacha12).shows(banner));
    }
    booted.insert(run.file());
  }
  MESSAGE(booted.size() << " Diablo 44 runs booted of " << BANNERS.size());
  CHECK_FALSE(booted.empty());
}

TEST_SUITE_END();

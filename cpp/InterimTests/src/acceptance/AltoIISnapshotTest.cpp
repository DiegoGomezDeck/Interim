#include "doctest.h"

#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiabloDrive.hpp"
#include "disk/DiskAddress.hpp"
#include "disk/DiskRecord.hpp"
#include "disk/DiskUnit.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "system/Alto.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

class AltoIIPROMFolders : public PROMImages {
private:
  const PROMImageFiles _proms;
  const PROMImageFiles _dispatchPROMs;

  const PROMImages* folderOf(const std::string& prom) const {
    return prom.rfind("ACSOURCE.", 0) == 0 ? (const PROMImages*) &_dispatchPROMs : &_proms;
  }

public:
  AltoIIPROMFolders() :
    _proms(AltoIIPROMs::folder()),
    _dispatchPROMs(AltoIIPROMs::dispatchFolder())
  {
  }

  int size(const std::string& prom) const override {
    return folderOf(prom)->size(prom);
  }

  unsigned int read(const std::string& prom, int address) const override {
    return folderOf(prom)->read(prom, address);
  }

};

static void copyPack(const DiskPack& from, DiskPack* to) {
  const DiskRecord records[] = {DiskRecord::HEADER, DiskRecord::LABEL, DiskRecord::DATA};
  for (int cylinder = 0; cylinder < from.geometry().cylinders(); cylinder++) {
    for (int head = 0; head < DiskAddress::HEADS; head++) {
      for (int sector = 0; sector < DiskAddress::TRACK_SECTORS; sector++) {
        for (const DiskRecord record : records) {
          for (int word = 0; word < DiabloDrive::wordsOf(record); word++) {
            to->write(cylinder, head, sector, record, word, from.read(cylinder, head, sector, record, word));
          }
        }
      }
    }
  }
}

static bool showTheSameFrame(const Alto& first, const Alto& second) {
  for (int scanline = 0; scanline < FrameBuffer::HEIGHT; scanline++) {
    for (int word = 0; word < FrameBuffer::SCANLINE_WORDS; word++) {
      if (first.frameBuffer().word(scanline, word) != second.frameBuffer().word(scanline, word)) {
        return false;
      }
    }
  }
  return true;
}

TEST_CASE("Alto II XM booting xmsmall.dsk with the real PROMs, saved to a snapshot 30000000 microcycles in, halfway through its boot, and restored in another Alto with a copy of its pack, runs on as the one saved: after 40000000 more microcycles both save the same snapshot, show the same frame, the Executive's banner \"Alto Executive/12\" in Gacha12, and leave the same pack" * doctest::skip(!AltoIIPROMs::present() || !AltoIIDisks::present("xmsmall.dsk") || !AltoFonts::present())) {
  const int                  savedCycles = 30000000;
  const int                  laterCycles = 40000000;
  const ALFont               gacha12     = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const AltoIIPROMFolders    proms;
  const AltoIIXMSystem       system;
  const OneKRAMConfiguration controlRAM;
  DiskPackFile               savedPack(AltoIIDisks::path("xmsmall.dsk"));
  DiskPackFile               restoredPack(AltoIIDisks::path("xmsmall.dsk"));
  Alto                       saved(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS);
  Alto                       restored(&proms, &system, &controlRAM, AltoHardware::DEFAULT_HOST_ADDRESS);
  saved.machine()->loadPack(DiskUnit::DP0, &savedPack);
  restored.machine()->loadPack(DiskUnit::DP0, &restoredPack);
  saved.run(savedCycles);
  SnapshotCopy::copy(saved, &restored);
  copyPack(savedPack, &restoredPack);
  CHECK(restored.cycles() == savedCycles);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  saved.run(laterCycles);
  restored.run(laterCycles);
  CHECK(!restored.isHalted());
  CHECK(restored.cycles() == (long long) savedCycles + laterCycles);
  CHECK(SnapshotCopy::savesTheSame(saved, restored));
  CHECK(showTheSameFrame(saved, restored));
  CHECK(ScreenText(restored.frameBuffer(), gacha12).shows("Alto Executive/12"));
  CHECK(restoredPack.bytes() == savedPack.bytes());
}

TEST_SUITE_END();

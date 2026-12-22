#include "doctest.h"

#include "BackgroundColor.hpp"
#include "Run.hpp"
#include "RunText.hpp"


TEST_CASE("RunText details a run as the web launcher's chips do: its Alto, its control RAM and the file of its pack") {
  const Run run("xmsmall.json", "xmsmall", "", "", "", "Alto II XM", "1K", 042, "none", "contralto2/Disks/xmsmall.dsk", "", false, false, {}, {}, BackgroundColor::BLACK);
  CHECK(RunText::details(run) == "Alto II XM · 1K control RAM · drive 0: xmsmall.dsk");
}

TEST_CASE("RunText details the pack of drive 1 only when the run names one") {
  const Run run("st80-st80src.json", "st80src", "", "", "", "Alto II XM", "3K", 042, "none", "disks/diablo/good/maststlk.dsk", "disks/diablo/good/st80src.dsk", false, false, {}, {}, BackgroundColor::BLACK);
  CHECK(RunText::details(run) == "Alto II XM · 3K control RAM · drive 0: maststlk.dsk · drive 1: st80src.dsk");
}

TEST_CASE("RunText details a run with no pack in drive 0 as the web does, none") {
  const Run run("music.json", "music", "", "", "", "Alto I", "1K", 042, "none", "", "", false, false, {}, {}, BackgroundColor::BLACK);
  CHECK(RunText::details(run) == "Alto I · 1K control RAM · drive 0: none");
}

#include "doctest.h"

#include "Background.hpp"
#include "Run.hpp"
#include "RunText.hpp"

#include <string>
#include <vector>


TEST_CASE("RunText details a run as the web launcher's chips do: its Alto, its control RAM and the file of its pack") {
  const Run run("xmsmall.json", "xmsmall", "", "", "", "Alto II XM", "1K", 042, "none", "contralto2/Disks/xmsmall.dsk", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON);
  CHECK(RunText::details(run) == std::vector<std::string>{"Alto II XM", "1K control RAM", "drive 0: xmsmall.dsk"});
}

TEST_CASE("RunText details the pack of drive 1 only when the run names one") {
  const Run run("st80-st80src.json", "st80src", "", "", "", "Alto II XM", "3K", 042, "none", "disks/diablo/good/maststlk.dsk", "disks/diablo/good/st80src.dsk", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON);
  CHECK(RunText::details(run) == std::vector<std::string>{"Alto II XM", "3K control RAM", "drive 0: maststlk.dsk", "drive 1: st80src.dsk"});
}

TEST_CASE("RunText details a run with no pack in drive 0 as the web does, none") {
  const Run run("music.json", "music", "", "", "", "Alto I", "1K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON);
  CHECK(RunText::details(run) == std::vector<std::string>{"Alto I", "1K control RAM", "drive 0: none"});
}

TEST_CASE("RunText explains which packs the app lacks and how to put them in it") {
  CHECK(RunText::missingPacks({"disks/diablo/good/xmst76.dsk44", "disks/diablo/good/st76.dsk"}) ==
        "The app was built without xmst76.dsk44, st76.dsk.\n\nRun ./fetch-resources.sh and, when it ends, build the app again.");
}

TEST_CASE("RunText names in one line the packs the app was built without") {
  CHECK(RunText::builtWithout({"disks/diablo/good/xmst76.dsk44", "disks/diablo/good/st76.dsk"}) == "the app was built without xmst76.dsk44, st76.dsk");
}

TEST_CASE("RunText sends who lacks the pack of Ivy, which no archive has, to the script that builds it, after the one that fetches the others when they are missing too") {
  CHECK(RunText::missingPacks({"disks/trident/ivy.dsk300"}) ==
        "The app was built without ivy.dsk300.\n\nRun ./build-ivy-pack.sh and, when it ends, build the app again.");
  CHECK(RunText::missingPacks({"disks/diablo/good/IFS.dsk", "disks/trident/ivy.dsk300"}) ==
        "The app was built without IFS.dsk, ivy.dsk300.\n\nRun ./fetch-resources.sh, then ./build-ivy-pack.sh and, when it ends, build the app again.");
}

TEST_CASE("RunText sends who lacks the pack of TeX, which no archive has, to the script that compiles it, after those of the other packs") {
  CHECK(RunText::missingPacks({"disks/diablo/tex.dsk44"}) ==
        "The app was built without tex.dsk44.\n\nRun ./build-tex-pack.sh and, when it ends, build the app again.");
  CHECK(RunText::notInTheApp({"disks/diablo/tex.dsk44", "disks/trident/ivy.dsk300", "disks/diablo/good/IFS.dsk"}) ==
        "Not in the app: ./fetch-resources.sh, then ./build-ivy-pack.sh, then ./build-tex-pack.sh, then build again");
}

TEST_CASE("RunText sends who lacks the pack of Straw, which no archive has, to the script that compiles it, after those of the other packs") {
  CHECK(RunText::missingPacks({"disks/diablo/straw.dsk44"}) ==
        "The app was built without straw.dsk44.\n\nRun ./build-straw-pack.sh and, when it ends, build the app again.");
  CHECK(RunText::notInTheApp({"disks/diablo/straw.dsk44", "disks/diablo/mockingbird.dsk44"}) ==
        "Not in the app: ./build-mockingbird-pack.sh, then ./build-straw-pack.sh, then build again");
}

TEST_CASE("RunText sends who lacks the pack of Beads, which no archive has, to the script that compiles it, after those of the other packs") {
  CHECK(RunText::missingPacks({"disks/diablo/beads.dsk44"}) ==
        "The app was built without beads.dsk44.\n\nRun ./build-beads-pack.sh and, when it ends, build the app again.");
  CHECK(RunText::notInTheApp({"disks/diablo/beads.dsk44", "disks/diablo/straw.dsk44"}) ==
        "Not in the app: ./build-straw-pack.sh, then ./build-beads-pack.sh, then build again");
}

TEST_CASE("RunText sends who lacks the pack of SHAZAM, which no archive has, to the script that compiles it, after those of the other packs") {
  CHECK(RunText::missingPacks({"disks/diablo/shazam.dsk"}) ==
        "The app was built without shazam.dsk.\n\nRun ./build-shazam-pack.sh and, when it ends, build the app again.");
  CHECK(RunText::notInTheApp({"disks/diablo/shazam.dsk", "disks/diablo/beads.dsk44"}) ==
        "Not in the app: ./build-beads-pack.sh, then ./build-shazam-pack.sh, then build again");
}

TEST_CASE("RunText sends who lacks the pack of Poplar, which no archive has, to the script that compiles it, after those of the other packs") {
  CHECK(RunText::missingPacks({"disks/diablo/poplar.dsk44"}) ==
        "The app was built without poplar.dsk44.\n\nRun ./build-poplar-pack.sh and, when it ends, build the app again.");
  CHECK(RunText::notInTheApp({"disks/diablo/poplar.dsk44", "disks/diablo/shazam.dsk"}) ==
        "Not in the app: ./build-shazam-pack.sh, then ./build-poplar-pack.sh, then build again");
}

TEST_CASE("RunText sends who lacks the pack of BOUNCE, which no archive has, to the script that compiles it, after those of the other packs") {
  CHECK(RunText::missingPacks({"disks/diablo/bounce.dsk"}) ==
        "The app was built without bounce.dsk.\n\nRun ./build-bounce-pack.sh and, when it ends, build the app again.");
  CHECK(RunText::notInTheApp({"disks/diablo/bounce.dsk", "disks/diablo/poplar.dsk44"}) ==
        "Not in the app: ./build-poplar-pack.sh, then ./build-bounce-pack.sh, then build again");
}

TEST_CASE("RunText sends who lacks the pack of Mockingbird, which no archive has, to the script that compiles it, after those of the other packs") {
  CHECK(RunText::missingPacks({"disks/diablo/mockingbird.dsk44"}) ==
        "The app was built without mockingbird.dsk44.\n\nRun ./build-mockingbird-pack.sh and, when it ends, build the app again.");
  CHECK(RunText::notInTheApp({"disks/diablo/mockingbird.dsk44", "disks/diablo/tex.dsk44"}) ==
        "Not in the app: ./build-tex-pack.sh, then ./build-mockingbird-pack.sh, then build again");
}

TEST_CASE("RunText says in the row of a run which script puts in the app the packs it lacks") {
  CHECK(RunText::notInTheApp({"disks/diablo/good/st76.dsk"}) == "Not in the app: ./fetch-resources.sh, then build again");
  CHECK(RunText::notInTheApp({"disks/trident/ivy.dsk300"}) == "Not in the app: ./build-ivy-pack.sh, then build again");
}

TEST_CASE("RunText says which script puts on the server a pack it lacks, compressed or not, before serve-wasm.sh compresses it") {
  CHECK(RunText::notOnTheServer("disks/diablo/good/st76.dsk") == "Run ./fetch-resources.sh and then ./serve-wasm.sh again.");
  CHECK(RunText::notOnTheServer("disks/trident/ivy.dsk300") == "Run ./build-ivy-pack.sh and then ./serve-wasm.sh again.");
}

#include "doctest.h"

#include "Background.hpp"
#include "Run.hpp"
#include "fakes/ResourceFilesFake.hpp"

#include <string>
#include <vector>


static const std::string APP        = "/app";
static const std::string RESTRICTED = "/app/restricted";

static Run smalltalk80(const std::string& drive1) {
  return Run("st80-maststlk.json", "Smalltalk-80 (maststlk)", "", "", "screenshots/st80-maststlk.png", "Alto II XM", "3K", 042, "none", "disks/diablo/good/maststlk.dsk", drive1, false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
}

static Run spruceWithTridents(const std::vector<std::string>& tridents) {
  return Run("spruce-server-trident.json", "Spruce", "", "", "", "Alto II XM", "1K", 042, "none", "disks/diablo/good/spruce-server.dsk", "", false, false, "", false, {}, {}, tridents, Background::none(), Run::AUTO_AND_BUTTON, "");
}

static Run noPacks() {
  return Run("blank.json", "Blank", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
}

static Run withOwnROMs() {
  return Run("sieve.json", "Sieve", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "roms/sieve");
}

TEST_CASE("Run finds its packs and its screenshot in the restricted resources folder they are relative to") {
  const Run run = smalltalk80("disks/diablo/good/st80src.dsk");
  CHECK(run.drive0In(RESTRICTED) == "/app/restricted/disks/diablo/good/maststlk.dsk");
  CHECK(run.drive1In(RESTRICTED) == "/app/restricted/disks/diablo/good/st80src.dsk");
  CHECK(run.screenshotIn(APP) == "/app/screenshots/st80-maststlk.png");
}

TEST_CASE("Run gives the Ethernet host address wired on the backplane of the Alto it runs on") {
  const Run server("ftp-server.json", "FTP server", "", "", "", "Alto II XM", "1K", 0123, "none", "", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
  CHECK(server.hostAddress() == 0123);
}

TEST_CASE("Run on another host address is the same run on an Alto wired with that address, as a host chooses it for the cable") {
  const Run cabled("cable-diag.json", "Ethernet cable (diag)", "", "", "", "Alto II XM", "1K", 042, "udp", "contralto2/Disks/diag.dsk", "", false, false, "loudspeaker", true, {"games"}, {RunCommand("Start FTP", "Ftp")}, {}, Background("#24483e"), Run::AUTO_AND_BUTTON, "");
  const Run chosen = cabled.onHostAddress(0101);
  CHECK(chosen.hostAddress() == 0101);
  CHECK(chosen.file() == "cable-diag.json");
  CHECK(chosen.name() == "Ethernet cable (diag)");
  CHECK(chosen.isOnUDPCable());
  CHECK(chosen.drive0() == "contralto2/Disks/diag.dsk");
  CHECK(chosen.hasLoudspeaker());
  CHECK(chosen.playsAudioDAC());
  CHECK(chosen.topics() == std::vector<std::string>{"games"});
  CHECK(chosen.commands().size() == 1);
  CHECK(chosen.background().color() == "#24483e");
  CHECK(cabled.hostAddress() == 042);
}

TEST_CASE("Run keeps how its Alto is powered on another host address, on another background and with other packs") {
  const Run waiting("waiting.json", "Waiting", "", "", "", "Alto II XM", "1K", 0101, "none", "", "", false, false, "", false, {}, {}, {}, Background::none(), Run::BUTTON, "");
  CHECK_FALSE(waiting.startsByItself());
  CHECK_FALSE(Run(waiting).startsByItself());
  CHECK_FALSE(waiting.onHostAddress(0102).startsByItself());
  CHECK_FALSE(waiting.onBackground(Background("#24483e")).startsByItself());
  CHECK_FALSE(waiting.withPacks("disks/one.dsk", "").startsByItself());
}

TEST_CASE("Run keeps the keys its Alto boots with on another host address, on another background and with other packs") {
  const std::vector<std::string> netExec = { "BS", "QUOTE" };
  const Run                      run     = noPacks().withBootKeys(netExec);
  CHECK(noPacks().bootKeys().empty());
  CHECK(run.bootKeys() == netExec);
  CHECK(run.file() == "blank.json");
  CHECK(run.onHostAddress(0102).bootKeys() == netExec);
  CHECK(run.onBackground(Background("#24483e")).bootKeys() == netExec);
  CHECK(run.withPacks("disks/one.dsk", "").bootKeys() == netExec);
}

TEST_CASE("Run on another background is the same run on that background, as a room puts its machines on its own") {
  const Run green("green.json", "Green", "", "", "", "Alto II XM", "1K", 0101, "none", "disks/green.dsk", "", false, false, "loudspeaker", true, {"games"}, {}, {}, Background("#24483e"), Run::AUTO_AND_BUTTON, "");
  const Run paper = green.onBackground(Background("#f3ead2"));
  CHECK(paper.background().color() == "#f3ead2");
  CHECK(paper.file() == "green.json");
  CHECK(paper.hostAddress() == 0101);
  CHECK(paper.drive0() == "disks/green.dsk");
  CHECK(paper.hasLoudspeaker());
  CHECK(paper.playsAudioDAC());
  CHECK(paper.topics() == std::vector<std::string>{"games"});
  CHECK(green.background().color() == "#24483e");
}

TEST_CASE("Run with other Diablo packs is the same run with those packs in its drives, as a page puts a pack from the user's computer in one") {
  const Run printing("spruce.json", "Spruce", "", "", "", "Alto I", "3K", 0101, "none", "disks/spruce.dsk", "", false, true, "loudspeaker", true, {"games"}, {RunCommand("Start Spruce", "spruce")}, {"blank T-80"}, Background("#24483e"), Run::AUTO_AND_BUTTON, "");
  const Run chosen = printing.withPacks("mine/drive0.dsk", "mine/drive1.dsk");
  CHECK(chosen.drive0() == "mine/drive0.dsk");
  CHECK(chosen.drive1() == "mine/drive1.dsk");
  CHECK(chosen.file() == "spruce.json");
  CHECK(chosen.name() == "Spruce");
  CHECK(chosen.systemName() == "Alto I");
  CHECK(chosen.controlRAM() == "3K");
  CHECK(chosen.hostAddress() == 0101);
  CHECK(chosen.printsOnDover());
  CHECK(chosen.hasLoudspeaker());
  CHECK(chosen.playsAudioDAC());
  CHECK(chosen.topics() == std::vector<std::string>{"games"});
  CHECK(chosen.commands().size() == 1);
  CHECK(chosen.tridents() == std::vector<std::string>{"blank T-80"});
  CHECK(chosen.background().color() == "#24483e");
  CHECK_FALSE(printing.withPacks("", "").hasDrive0());
  CHECK(printing.drive0() == "disks/spruce.dsk");
}

TEST_CASE("Run's copy is the same run, every field of the original, with commands and Trident packs of its own") {
  const Run original("cable-diag.json", "Ethernet cable (diag)", "Diagnostics", "Press Start", "screenshots/diag.png", "Alto I", "3K", 0101, "udp",
                     "contralto2/Disks/diag.dsk", "contralto2/Disks/tdisk4.dsk", true, true, "loudspeaker", true, {"games"}, {RunCommand("Start FTP", "Ftp")}, {"blank T-80"}, Background("#24483e", "backgrounds/parc.jpg", "tile", "PARC, 2006"), Run::AUTO_AND_BUTTON, "roms/sieve");
  const Run copy(original);
  CHECK(copy.file() == "cable-diag.json");
  CHECK(copy.name() == "Ethernet cable (diag)");
  CHECK(copy.description() == "Diagnostics");
  CHECK(copy.help() == "Press Start");
  CHECK(copy.screenshot() == "screenshots/diag.png");
  CHECK(copy.systemName() == "Alto I");
  CHECK(copy.controlRAM() == "3K");
  CHECK(copy.hostAddress() == 0101);
  CHECK(copy.ethernet() == "udp");
  CHECK(copy.drive0() == "contralto2/Disks/diag.dsk");
  CHECK(copy.drive1() == "contralto2/Disks/tdisk4.dsk");
  CHECK(copy.featured());
  CHECK(copy.printsOnDover());
  CHECK(copy.hasLoudspeaker());
  CHECK(copy.playsAudioDAC());
  CHECK(copy.topics() == std::vector<std::string>{"games"});
  REQUIRE(copy.commands().size() == 1);
  CHECK(copy.commands()[0].label() == "Start FTP");
  CHECK(copy.commands()[0].text() == "Ftp");
  CHECK(copy.tridents() == std::vector<std::string>{"blank T-80"});
  CHECK(copy.background().color() == "#24483e");
  CHECK(copy.background().image() == "backgrounds/parc.jpg");
  CHECK(copy.background().fit() == "tile");
  CHECK(copy.background().credit() == "PARC, 2006");
  CHECK(copy.roms() == "roms/sieve");
  CHECK(&copy.commands() != &original.commands());
  CHECK(&copy.tridents() != &original.tridents());
}

TEST_CASE("Run tells whether the Alto it runs on is plugged into the UDP cable, ContrAlto 2's broadcasts on 42424, or into no cable") {
  const Run cabled("ftp-server.json", "FTP server", "", "", "", "Alto II XM", "1K", 0123, "udp", "", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
  CHECK(cabled.ethernet() == "udp");
  CHECK(cabled.isOnUDPCable());
  CHECK(noPacks().ethernet() == "none");
  CHECK_FALSE(noPacks().isOnUDPCable());
}

TEST_CASE("Run has a background color when it is not on the plain gray of a run that does not say one") {
  const Run green("green.json", "Green", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background("#24483e"), Run::AUTO_AND_BUTTON, "");
  CHECK(green.background().hasColor());
  CHECK(Background("#000000").hasColor());
  CHECK_FALSE(noPacks().background().hasColor());
}

TEST_CASE("Run finds its files also in a folder named with a final slash") {
  CHECK(smalltalk80("").drive0In(RESTRICTED + "/") == "/app/restricted/disks/diablo/good/maststlk.dsk");
}

TEST_CASE("Run finds no path for a pack or a screenshot it does not name") {
  const Run run = noPacks();
  CHECK(run.drive0In(RESTRICTED).empty());
  CHECK(run.drive1In(RESTRICTED).empty());
  CHECK(run.screenshotIn(APP).empty());
}

TEST_CASE("Run is available when the restricted resources have every pack it names") {
  ResourceFilesFake files;
  files.add("/app/restricted/disks/diablo/good/maststlk.dsk");
  files.add("/app/restricted/disks/diablo/good/st80src.dsk");
  CHECK(smalltalk80("disks/diablo/good/st80src.dsk").isAvailableIn(RESTRICTED, &files));
}

TEST_CASE("Run is unavailable when a pack it names is missing, as the restricted resources never go into git") {
  ResourceFilesFake files;
  files.add("/app/restricted/disks/diablo/good/maststlk.dsk");
  CHECK_FALSE(smalltalk80("disks/diablo/good/st80src.dsk").isAvailableIn(RESTRICTED, &files));
  const ResourceFilesFake none;
  CHECK_FALSE(smalltalk80("").isAvailableIn(RESTRICTED, &none));
}

TEST_CASE("Run with no pack is available: the Alto boots nothing, as on the web") {
  const ResourceFilesFake files;
  CHECK(noPacks().isAvailableIn(RESTRICTED, &files));
}

TEST_CASE("Run names the packs that the restricted resources lack, so that the app can say why it does not open the run") {
  ResourceFilesFake files;
  CHECK(smalltalk80("disks/diablo/good/st80src.dsk").missingPacksIn(RESTRICTED, &files) ==
        std::vector<std::string>({"disks/diablo/good/maststlk.dsk", "disks/diablo/good/st80src.dsk"}));
  files.add("/app/restricted/disks/diablo/good/maststlk.dsk");
  CHECK(smalltalk80("disks/diablo/good/st80src.dsk").missingPacksIn(RESTRICTED, &files) == std::vector<std::string>({"disks/diablo/good/st80src.dsk"}));
  CHECK(smalltalk80("").missingPacksIn(RESTRICTED, &files).empty());
}

TEST_CASE("Run names the Trident packs that the restricted resources lack, but not a blank pack nor an empty drive") {
  ResourceFilesFake files;
  files.add("/app/restricted/disks/diablo/good/spruce-server.dsk");
  const Run spruce = spruceWithTridents({"disks/trident/spruce-server.dsk300", "blank T-300", "", "", "", "", "", ""});
  CHECK(spruce.missingPacksIn(RESTRICTED, &files) == std::vector<std::string>({"disks/trident/spruce-server.dsk300"}));
}

TEST_CASE("Run shows its screenshot only when the app has it") {
  ResourceFilesFake files;
  CHECK_FALSE(smalltalk80("").hasScreenshotIn(APP, &files));
  files.add("/app/screenshots/st80-maststlk.png");
  CHECK(smalltalk80("").hasScreenshotIn(APP, &files));
  CHECK_FALSE(noPacks().hasScreenshotIn(APP, &files));
}

TEST_CASE("Run finds the Trident packs it names in the restricted resources folder, and leaves a blank pack and an empty drive as they are") {
  const Run run = spruceWithTridents({"disks/trident/spruce-server.dsk300", "", "blank T-80", "", "", "", "", ""});
  CHECK(run.tridentsIn(RESTRICTED) == std::vector<std::string>({"/app/restricted/disks/trident/spruce-server.dsk300", "", "blank T-80", "", "", "", "", ""}));
  CHECK(noPacks().tridentsIn(RESTRICTED).empty());
}

TEST_CASE("Run is unavailable when a Trident pack it names is missing; a blank pack is always there") {
  ResourceFilesFake files;
  files.add("/app/restricted/disks/diablo/good/spruce-server.dsk");
  const Run spruce = spruceWithTridents({"disks/trident/spruce-server.dsk300", "blank T-300", "", "", "", "", "", ""});
  CHECK_FALSE(spruce.isAvailableIn(RESTRICTED, &files));
  files.add("/app/restricted/disks/trident/spruce-server.dsk300");
  CHECK(spruce.isAvailableIn(RESTRICTED, &files));
}

TEST_CASE("Run finds its own ROM images in the resources folder, and uses those of Xerox when it names none") {
  CHECK(withOwnROMs().romFolderIn(APP, "/app/restricted/ROM") == "/app/roms/sieve");
  CHECK(withOwnROMs().romFolderIn("", "/proms") == "/roms/sieve");
  CHECK(noPacks().romFolderIn(APP, "/app/restricted/ROM") == "/app/restricted/ROM");
}

TEST_CASE("Run keeps its own ROMs on another host address, on another background and with other packs") {
  CHECK(withOwnROMs().onHostAddress(0102).roms() == "roms/sieve");
  CHECK(withOwnROMs().onBackground(Background("#24483e")).roms() == "roms/sieve");
  CHECK(withOwnROMs().withPacks("disks/one.dsk", "").roms() == "roms/sieve");
}

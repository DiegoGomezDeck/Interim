#include "doctest.h"

#include "Background.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "Run.hpp"
#include "panels/InfoText.hpp"

#include <ostream>
#include <vector>


static std::ostream& operator<<(std::ostream& stream, const InfoLine& line) {
  return stream << (int) line.style() << " \"" << line.text() << "\"";
}

static const Run PINBALL("pinball.json", "Pinball", "Bounce the ball off `Pinball`'s bumpers.", "Type `Pinball` and RETURN.", "", "Alto II XM", "1K", 042, "none", "contralto2/Disks/games.dsk", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON);
static const Run BLANK("blank.json", "Blank", "", "", "", "Alto I", "3K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON);

static Room twoStations() {
  return RoomJSON::read("two-stations.json", "{\"name\": \"Two stations\", \"description\": \"On a `cable`\", "
                                             "\"machines\": [{\"label\": \"101\", \"drive0\": null}, {\"label\": \"102\", \"drive0\": null}]}");
}

TEST_CASE("InfoText of a room names it and describes it, with its commands in code, as the web's panel does, and leaves its Altos to their cards and how to use the app to the general help") {
  const Room                  room  = twoStations();
  const std::vector<InfoLine> lines = InfoText::of(room);
  REQUIRE(lines.size() >= 2);
  CHECK(lines[0] == InfoLine(InfoStyle::NAME, { MarkedRun("Two stations", false) }));
  CHECK(lines[1] == InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("On a ", false), MarkedRun("cable", true) }));
}

TEST_CASE("InfoText of a room says under a heading, last, where its packs and the PROMs of its Altos come from: the name, the site and what was done to it") {
  const std::vector<InfoLine> lines = InfoText::of(Room(PINBALL));
  REQUIRE(lines.size() == 5);
  CHECK(lines[2] == InfoLine(InfoStyle::HEADING, { MarkedRun("Where its packs and PROMs come from", false) }));
  CHECK(lines[3] == InfoLine(InfoStyle::TEXT, { MarkedRun("games.dsk: ContrAlto 2. The disk image, as it is there.", false) }));
  CHECK(lines[4].text().rfind("PROMs of the Alto II XM: ContrAlto 2. ", 0) == 0);
}

TEST_CASE("InfoText of an Alto shows its kind and control RAM, its description and its help, with their commands in code, and the pack in each drive, or none") {
  CHECK(InfoText::ofAlto(PINBALL) == std::vector<InfoLine>({
    InfoLine(InfoStyle::DETAILS, { MarkedRun("Alto II XM, 1K control RAM", false) }),
    InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("Bounce the ball off ", false), MarkedRun("Pinball", true), MarkedRun("'s bumpers.", false) }),
    InfoLine(InfoStyle::HELP, { MarkedRun("Type ", false), MarkedRun("Pinball", true), MarkedRun(" and RETURN.", false) }),
    InfoLine(InfoStyle::HEADING, { MarkedRun("Drives", false) }),
    InfoLine(InfoStyle::TEXT, { MarkedRun("Drive 0: contralto2/Disks/games.dsk", false) }),
    InfoLine(InfoStyle::TEXT, { MarkedRun("Drive 1: none", false) })
  }));
}

TEST_CASE("InfoText of an Alto leaves out the description and the help it does not have") {
  const std::vector<InfoLine> lines = InfoText::ofAlto(BLANK);
  REQUIRE(lines.size() == 4);
  CHECK(lines[1] == InfoLine(InfoStyle::HEADING, { MarkedRun("Drives", false) }));
}

TEST_CASE("InfoText says whose the image of the background is, under a heading, when the room says it") {
  const Run                   parc("parc.json", "PARC", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background("#000000", "backgrounds/parc.jpg", "fill", "PARC, 2006"), Run::AUTO_AND_BUTTON);
  const std::vector<InfoLine> lines = InfoText::of(Room(parc));
  REQUIRE(lines.size() >= 3);
  CHECK(lines[1] == InfoLine(InfoStyle::HEADING, { MarkedRun("Background", false) }));
  CHECK(lines[2] == InfoLine(InfoStyle::TEXT, { MarkedRun("PARC, 2006", false) }));
}

TEST_CASE("InfoText tells the status of a running Alto as the web does, and its speed once measured") {
  CHECK(InfoText::running() == "Running.");
  CHECK(InfoText::runningAt(Speed(5870000, 1000, 60, 600)) == "Running at 5.9 Mcycles/s · 1.00× real time");
}

TEST_CASE("InfoText tells where a halted Alto stopped, as the web does") {
  CHECK(InfoText::halted("the microcode jumped to 0", 1234) == "Halted at cycle 1234: the microcode jumped to 0");
}

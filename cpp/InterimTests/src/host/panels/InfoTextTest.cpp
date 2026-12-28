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

TEST_CASE("InfoText of a room describes it, with its commands in code, and leaves its name to the header of the panel and its Altos to their cards") {
  const Room                  room  = twoStations();
  const std::vector<InfoLine> lines = InfoText::of(room);
  REQUIRE(lines.size() >= 1);
  CHECK(lines[0] == InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("On a ", false), MarkedRun("cable", true) }));
}

TEST_CASE("InfoText of a room says under a heading, last, where its packs and the PROMs of its Altos come from: the name, the site and what was done to it") {
  const std::vector<InfoLine> lines = InfoText::of(Room(PINBALL));
  REQUIRE(lines.size() == 4);
  CHECK(lines[1] == InfoLine(InfoStyle::HEADING, { MarkedRun("Packs and PROMs", false) }));
  CHECK(lines[2] == InfoLine(InfoStyle::TEXT, { MarkedRun("games.dsk: ContrAlto 2. The disk image, as it is there.", false) }));
  CHECK(lines[3].text().rfind("PROMs of the Alto II XM: ContrAlto 2. ", 0) == 0);
}

static InfoLine field(const std::string& name, const std::string& value) {
  return InfoLine(InfoStyle::FIELD, { MarkedRun(name, false), MarkedRun(value, false) });
}

TEST_CASE("InfoText says the model of an Alto: its system and its control RAM") {
  CHECK(InfoText::model(PINBALL) == "Alto II XM, 1K control RAM");
  CHECK(InfoText::model(BLANK) == "Alto I, 3K control RAM");
}

TEST_CASE("InfoText of the only Alto of a room shows its model, with its control RAM, and the file of the pack in each drive, or none, as the panel has the rest") {
  CHECK(InfoText::ofTheOnlyAlto(PINBALL) == std::vector<InfoLine>({
    field("Model", "Alto II XM, 1K control RAM"),
    field("Drive 0", "games.dsk"),
    field("Drive 1", "none")
  }));
}

TEST_CASE("InfoText of an Alto of several shows first its own description and help, with their commands in code") {
  const std::vector<InfoLine> lines = InfoText::ofAltoOfARoom(PINBALL);
  REQUIRE(lines.size() == 5);
  CHECK(lines[0] == InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("Bounce the ball off ", false), MarkedRun("Pinball", true), MarkedRun("'s bumpers.", false) }));
  CHECK(lines[1] == InfoLine(InfoStyle::HELP, { MarkedRun("Type ", false), MarkedRun("Pinball", true), MarkedRun(" and RETURN.", false) }));
  CHECK(lines[2] == field("Model", "Alto II XM, 1K control RAM"));
}

TEST_CASE("InfoText of an Alto of several that starts from a snapshot leaves out its help, which tells what to do from scratch") {
  const std::vector<InfoLine> lines = InfoText::ofAltoOfARoomFromASnapshot(PINBALL);
  REQUIRE(lines.size() == 4);
  CHECK(lines[0] == InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("Bounce the ball off ", false), MarkedRun("Pinball", true), MarkedRun("'s bumpers.", false) }));
  CHECK(lines[1] == field("Model", "Alto II XM, 1K control RAM"));
}

TEST_CASE("InfoText of an Alto of several leaves out the description and the help it does not have") {
  CHECK(InfoText::ofAltoOfARoom(BLANK) == InfoText::ofTheOnlyAlto(BLANK));
}

TEST_CASE("InfoText says whose the image of the background is, under a heading, when the room says it") {
  const Run                   parc("parc.json", "PARC", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background("#000000", "backgrounds/parc.jpg", "fill", "PARC, 2006"), Run::AUTO_AND_BUTTON);
  const std::vector<InfoLine> lines = InfoText::of(Room(parc));
  REQUIRE(lines.size() >= 2);
  CHECK(lines[0] == InfoLine(InfoStyle::HEADING, { MarkedRun("Background", false) }));
  CHECK(lines[1] == InfoLine(InfoStyle::TEXT, { MarkedRun("PARC, 2006", false) }));
}

TEST_CASE("InfoText tells whether an Alto runs or is off") {
  CHECK(InfoText::running() == "Running");
  CHECK(InfoText::off() == "Off");
}

TEST_CASE("InfoText tells where a halted Alto stopped, as the web does") {
  CHECK(InfoText::halted("the microcode jumped to 0", 1234) == "Halted at cycle 1234: the microcode jumped to 0");
}

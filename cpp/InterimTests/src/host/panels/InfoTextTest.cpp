#include "doctest.h"

#include "Background.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "Run.hpp"
#include "RunJSON.hpp"
#include "panels/InfoText.hpp"

#include <ostream>
#include <vector>


static std::ostream& operator<<(std::ostream& stream, const InfoLine& line) {
  return stream << (int) line.style() << " \"" << line.text() << "\"";
}

static const Run PINBALL("pinball.json", "Pinball", "Bounce the ball off `Pinball`'s bumpers.", "Type `Pinball` and RETURN.", "", "Alto II XM", "1K", 042, "none", "contralto2/Disks/games.dsk", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");
static const Run BLANK("blank.json", "Blank", "", "", "", "Alto I", "3K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background::none(), Run::AUTO_AND_BUTTON, "");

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

TEST_CASE("InfoText of a room with no pack and with ROMs of its own has no heading of where they come from") {
  CHECK(InfoText::of(RoomJSON::read("sieve.json", "{\"roms\": \"roms/sieve\", \"drive0\": null}")).empty());
}

static InfoLine field(const std::string& name, const std::string& value) {
  return InfoLine(InfoStyle::FIELD, { MarkedRun(name, false), MarkedRun(value, false) });
}

TEST_CASE("InfoText says the model of an Alto: its system and its control RAM") {
  CHECK(InfoText::model(PINBALL) == "Alto II XM, 1K control RAM");
  CHECK(InfoText::model(BLANK) == "Alto I, 3K control RAM");
}

static std::vector<InfoLine> devicesOf(const std::string& json) {
  return InfoText::devices(RunJSON::read("some.json", json));
}

TEST_CASE("InfoText says the devices of an Alto with nothing plugged in: no sound, no printer, and its host address on the Ethernet, in octal") {
  CHECK(devicesOf("{\"drive0\": null, \"hostAddress\": \"101\"}") == std::vector<InfoLine>({
    field("Sound", "none"),
    field("Printer", "none"),
    field("Ethernet", "host address 101")
  }));
}

TEST_CASE("InfoText says which device gives an Alto its sound: the audio DAC or the loudspeaker on the utility port, or both") {
  CHECK(devicesOf("{\"drive0\": null, \"playsAudioDAC\": true}").front() == field("Sound", "audio DAC"));
  CHECK(devicesOf("{\"drive0\": null, \"utilityPort\": \"loudspeaker\"}").front() == field("Sound", "loudspeaker on the utility port"));
  CHECK(devicesOf("{\"drive0\": null, \"playsAudioDAC\": true, \"utilityPort\": \"loudspeaker\"}").front() == field("Sound", "audio DAC, loudspeaker on the utility port"));
}

TEST_CASE("InfoText says which printer an Alto has: the Dover, on its Orbit board, or the HyType on the utility port, or both") {
  CHECK(devicesOf("{\"drive0\": null, \"printer\": \"dover\"}")[1] == field("Printer", "Dover laser printer, with its Orbit board"));
  CHECK(devicesOf("{\"drive0\": null, \"utilityPort\": \"hytype\"}")[1] == field("Printer", "HyType daisy wheel printer on the utility port"));
  CHECK(devicesOf("{\"drive0\": null, \"printer\": \"dover\", \"utilityPort\": \"hytype\"}")[1] == field("Printer", "Dover laser printer, with its Orbit board, HyType daisy wheel printer on the utility port"));
}

TEST_CASE("InfoText says each Trident drive with a pack, by its number, and leaves out the ones without") {
  const std::vector<InfoLine> devices = devicesOf("{\"drive0\": null, \"trident0\": \"disks/trident/ivy.dsk300\", \"trident7\": \"blank T-80\"}");
  REQUIRE(devices.size() == 5);
  CHECK(devices[3] == field("Trident 0", "ivy.dsk300"));
  CHECK(devices[4] == field("Trident 7", "blank T-80"));
}

TEST_CASE("InfoText of an Alto shows its model, with its control RAM, and its devices") {
  const std::vector<InfoLine> lines = InfoText::ofAltoWithoutItsHelp(PINBALL);
  CHECK(std::vector<InfoLine>(lines.begin() + 1, lines.end()) == std::vector<InfoLine>({
    field("Model", "Alto II XM, 1K control RAM"),
    field("Sound", "none"),
    field("Printer", "none"),
    field("Ethernet", "host address 42")
  }));
}

TEST_CASE("InfoText names the file of the pack in a drive, or says that it has none") {
  CHECK(InfoText::packIn("contralto2/Disks/games.dsk") == "games.dsk");
  CHECK(InfoText::packIn("") == "none");
}

TEST_CASE("InfoText names the snapshot that an Alto started from") {
  CHECK(InfoText::snapshot("Factorial of 3") == field("Snapshot", "Factorial of 3"));
}

TEST_CASE("InfoText of an Alto of several shows first its own description and help, with their commands in code") {
  const std::vector<InfoLine> lines = InfoText::ofAltoOfARoom(PINBALL);
  REQUIRE(lines.size() == 6);
  CHECK(lines[0] == InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("Bounce the ball off ", false), MarkedRun("Pinball", true), MarkedRun("'s bumpers.", false) }));
  CHECK(lines[1] == InfoLine(InfoStyle::HELP, { MarkedRun("Type ", false), MarkedRun("Pinball", true), MarkedRun(" and RETURN.", false) }));
  CHECK(lines[2] == field("Model", "Alto II XM, 1K control RAM"));
}

TEST_CASE("InfoText of an Alto shows its description and leaves out its help where the help of the room, or a snapshot, has the place of it") {
  const std::vector<InfoLine> lines = InfoText::ofAltoWithoutItsHelp(PINBALL);
  REQUIRE(lines.size() == 5);
  CHECK(lines[0] == InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("Bounce the ball off ", false), MarkedRun("Pinball", true), MarkedRun("'s bumpers.", false) }));
  CHECK(lines[1] == field("Model", "Alto II XM, 1K control RAM"));
}

TEST_CASE("InfoText of an Alto of several leaves out the description and the help it does not have") {
  CHECK(InfoText::ofAltoOfARoom(BLANK).front() == field("Model", "Alto I, 3K control RAM"));
}

TEST_CASE("InfoText says whose the image of the background is, under a heading, when the room says it") {
  const Run                   parc("parc.json", "PARC", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, "", false, {}, {}, {}, Background("#000000", "backgrounds/parc.jpg", "fill", "PARC, 2006"), Run::AUTO_AND_BUTTON, "");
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

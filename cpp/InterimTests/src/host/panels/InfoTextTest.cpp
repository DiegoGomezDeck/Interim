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

static const Run PINBALL("pinball.json", "Pinball", "Bounce the ball off `Pinball`'s bumpers.", "Type `Pinball` and RETURN.", "", "Alto II XM", "1K", 042, "none", "contralto2/Disks/games.dsk", "", false, false, {}, {}, Background::none());
static const Run BLANK("blank.json", "Blank", "", "", "", "Alto I", "3K", 042, "none", "", "", false, false, {}, {}, Background::none());

static Room twoStations() {
  return RoomJSON::read("two-stations.json", "{\"name\": \"Two stations\", \"description\": \"On a `cable`\", "
                                             "\"machines\": [{\"label\": \"101\", \"drive0\": null}, {\"label\": \"102\", \"drive0\": null}]}");
}

TEST_CASE("InfoText of a room names it and describes it, with its commands in code, as the web's panel does, and leaves its Altos to their cards") {
  const Room                  room  = twoStations();
  const std::vector<InfoLine> lines = InfoText::of(room);
  REQUIRE(lines.size() >= 3);
  CHECK(lines[0] == InfoLine(InfoStyle::NAME, { MarkedRun("Two stations", false) }));
  CHECK(lines[1] == InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("On a ", false), MarkedRun("cable", true) }));
  CHECK(lines[2] == InfoLine(InfoStyle::HEADING, { MarkedRun("Mouse", false) }));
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
  const Run                   parc("parc.json", "PARC", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, {}, {}, Background("#000000", "backgrounds/parc.jpg", "fill", "PARC, 2006"));
  const std::vector<InfoLine> lines = InfoText::of(Room(parc));
  REQUIRE(lines.size() >= 3);
  CHECK(lines[1] == InfoLine(InfoStyle::HEADING, { MarkedRun("Background", false) }));
  CHECK(lines[2] == InfoLine(InfoStyle::TEXT, { MarkedRun("PARC, 2006", false) }));
}

static std::vector<std::string> textsFrom(const std::vector<InfoLine>& lines, size_t first) {
  std::vector<std::string> texts;
  for (size_t index = first; index < lines.size(); index++) {
    texts.push_back(lines[index].text());
  }
  return texts;
}

TEST_CASE("InfoText ends with how the iPad's fingers, mouse, keyboard, clipboard and keyset work the Alto, as the web's Mouse panel does for its mouse, and where to read this info") {
  const std::vector<std::string> help = {
    "Mouse",
    "Drag a finger on the screen to move the mouse; a tap clicks RED.",
    "RED, YELLOW and BLUE are in the keyboard panel, in the row above its keys: a finger holds each one, several at once, while another drags.",
    "A USB or Bluetooth mouse moves it too: left button RED, middle YELLOW, right BLUE, and Option with the left button YELLOW.",
    "Keyboard",
    "Swipe up from the bottom edge for the Alto's keyboard, or type on a hardware one.",
    "Command-V of a hardware keyboard types the text of the clipboard on the Alto, and so does Paste, at the left of the row above the keys.",
    "SWAT is the bottom blank key. Abort, right of the space bar, holds left SHIFT and SWAT together, which stops the running program and goes back to the Executive.",
    "Keyset",
    "Swipe in from the left edge for the keyset's five keys, 0 to 4: a finger holds each one, several at once for a chord, as F5 to F9 of a hardware keyboard do.",
    "Screen",
    "Tap an Alto of a room to focus it. Its title opens its card, with what it is, what its hardware does and its commands; the icon of the title shows it alone, and brings the room back.",
    "Spread two fingers on an Alto to go, a stop at a time, to whole pixels, to all the free space and to that Alto alone; pinch them to go back.",
    "Info",
    "Swipe in from the right edge to read this info whenever the room around the screen hides it, and for the Lobby button."
  };
  CHECK(textsFrom(InfoText::of(Room(BLANK)), 1) == help);
}

TEST_CASE("InfoText tells the status of a running Alto as the web does, and its speed once measured") {
  CHECK(InfoText::running() == "Running.");
  CHECK(InfoText::runningAt(Speed(5870000, 1000, 60, 600)) == "Running at 5.9 Mcycles/s · 1.00× real time");
}

TEST_CASE("InfoText tells where a halted Alto stopped, as the web does") {
  CHECK(InfoText::halted("the microcode jumped to 0", 1234) == "Halted at cycle 1234: the microcode jumped to 0");
}

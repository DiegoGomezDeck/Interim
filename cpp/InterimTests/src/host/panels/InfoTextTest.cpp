#include "doctest.h"

#include "Background.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "Run.hpp"
#include "RunCatalogue.hpp"
#include "fakes/RunFolderFake.hpp"
#include "panels/InfoText.hpp"

#include <ostream>
#include <vector>


static std::ostream& operator<<(std::ostream& stream, const InfoLine& line) {
  return stream << (int) line.style() << " \"" << line.text() << "\"";
}

static const Run PINBALL("pinball.json", "Pinball", "Bounce the ball off `Pinball`'s bumpers.", "Type `Pinball` and RETURN.", "", "Alto II XM", "1K", 042, "none", "contralto2/Disks/games.dsk", "", false, false, {}, {}, Background::none());
static const Run BLANK("blank.json", "Blank", "", "", "", "Alto I", "3K", 042, "none", "", "", false, false, {}, {}, Background::none());

static std::vector<InfoLine> linesOf(const Run& run, InfoStyle style) {
  std::vector<InfoLine> lines;
  for (const InfoLine& line : InfoText::of(run)) {
    if (line.style() == style) {
      lines.push_back(line);
    }
  }
  return lines;
}

TEST_CASE("InfoText names the run first, and then its Alto and control RAM, as the web's header does") {
  const std::vector<InfoLine> lines = InfoText::of(PINBALL);
  REQUIRE(lines.size() >= 2);
  CHECK(lines[0] == InfoLine(InfoStyle::NAME, { MarkedRun("Pinball", false) }));
  CHECK(lines[1] == InfoLine(InfoStyle::DETAILS, { MarkedRun("Alto II XM, 1K control RAM", false) }));
}

TEST_CASE("InfoText shows the description and the help of the run with their commands in code, as the web does") {
  const std::vector<InfoLine> lines = InfoText::of(PINBALL);
  REQUIRE(lines.size() >= 4);
  CHECK(lines[2] == InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("Bounce the ball off ", false), MarkedRun("Pinball", true), MarkedRun("'s bumpers.", false) }));
  CHECK(lines[3] == InfoLine(InfoStyle::HELP, { MarkedRun("Type ", false), MarkedRun("Pinball", true), MarkedRun(" and RETURN.", false) }));
}

TEST_CASE("InfoText leaves out the description and the help a run does not have") {
  CHECK(linesOf(BLANK, InfoStyle::DESCRIPTION).empty());
  CHECK(linesOf(BLANK, InfoStyle::HELP).empty());
}

TEST_CASE("InfoText shows the pack in each drive, or none, under a heading, as the web's Drives panel does") {
  const std::vector<InfoLine> lines = InfoText::of(PINBALL);
  REQUIRE(lines.size() >= 7);
  CHECK(lines[4] == InfoLine(InfoStyle::HEADING, { MarkedRun("Drives", false) }));
  CHECK(lines[5] == InfoLine(InfoStyle::TEXT, { MarkedRun("Drive 0: contralto2/Disks/games.dsk", false) }));
  CHECK(lines[6] == InfoLine(InfoStyle::TEXT, { MarkedRun("Drive 1: none", false) }));
}

TEST_CASE("InfoText says whose the image of the background is, under a heading after the drives, when the run says it") {
  const Run parc("parc.json", "PARC", "", "", "", "Alto II XM", "1K", 042, "none", "", "", false, false, {}, {}, Background("#000000", "backgrounds/parc.jpg", "fill", "PARC, 2006"));
  const std::vector<InfoLine> lines = InfoText::of(parc);
  REQUIRE(lines.size() >= 7);
  CHECK(lines[5] == InfoLine(InfoStyle::HEADING, { MarkedRun("Background", false) }));
  CHECK(lines[6] == InfoLine(InfoStyle::TEXT, { MarkedRun("PARC, 2006", false) }));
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
    "Pinch it for whole pixels, spread two fingers to fill the page.",
    "Info",
    "Swipe in from the right edge to read this info whenever the room around the screen hides it, and for the Runs button."
  };
  CHECK(textsFrom(InfoText::of(PINBALL), 7) == help);
  CHECK(linesOf(PINBALL, InfoStyle::HEADING).size() == 6);
}

TEST_CASE("InfoText tells the status of a running Alto as the web does, and its speed once measured") {
  CHECK(InfoText::running() == "Running.");
  CHECK(InfoText::runningAt(Speed(5870000, 1000, 60, 600)) == "Running at 5.9 Mcycles/s · 1.00× real time");
}

TEST_CASE("InfoText tells where a halted Alto stopped, as the web does") {
  CHECK(InfoText::halted("the microcode jumped to 0", 1234) == "Halted at cycle 1234: the microcode jumped to 0");
}

static Room twoStations(const RunFolderFake* folder) {
  const RunCatalogue catalogue(folder);
  return Room::of(RoomJSON::read("two-stations.json", "{\"name\": \"Two stations\", \"description\": \"On a cable\", \"help\": \"Type `Ftp` on both.\", "
                                                      "\"machines\": [{\"run\": \"pinball\", \"label\": \"101 Alto II XM\"}, {\"run\": \"pinball\", \"label\": \"102 Alto II XM\"}]}"), &catalogue);
}

TEST_CASE("InfoText of an Alto of a room shows the room first, its name, description and help, then the label of the Alto as a name, as it is written, then the Alto's run") {
  RunFolderFake folder;
  folder.add("pinball.json", "{\"name\": \"Pinball\", \"description\": \"Bounce the ball off `Pinball`'s bumpers.\", \"help\": \"Type `Pinball` and RETURN.\", \"drive0\": \"contralto2/Disks/games.dsk\"}");
  const Room                  room  = twoStations(&folder);
  const std::vector<InfoLine> lines = InfoText::of(room, 1);
  const std::vector<InfoLine> run   = InfoText::of(room.machine(1).run());
  REQUIRE(lines.size() == run.size() + 4);
  CHECK(lines[0] == InfoLine(InfoStyle::NAME, { MarkedRun("Two stations", false) }));
  CHECK(lines[1] == InfoLine(InfoStyle::DESCRIPTION, { MarkedRun("On a cable", false) }));
  CHECK(lines[2] == InfoLine(InfoStyle::HELP, { MarkedRun("Type ", false), MarkedRun("Ftp", true), MarkedRun(" on both.", false) }));
  CHECK(lines[3] == InfoLine(InfoStyle::NAME, { MarkedRun("102 Alto II XM", false) }));
  for (size_t line = 0; line < run.size(); line++) {
    CHECK(lines[line + 4] == run[line]);
  }
}

TEST_CASE("InfoText of the only Alto of a room of a run shows just the run, as a host shows one Alto") {
  const Room room(PINBALL);
  CHECK(InfoText::of(room, 0) == InfoText::of(PINBALL));
}

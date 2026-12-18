#include "doctest.h"

#include "InfoText.hpp"
#include "Run.hpp"

#include <ostream>
#include <vector>


static std::ostream& operator<<(std::ostream& stream, const InfoLine& line) {
  return stream << (int) line.style() << " \"" << line.text() << "\"";
}

static const Run PINBALL("pinball.json", "Pinball", "Bounce the ball off `Pinball`'s bumpers.", "Type `Pinball` and RETURN.", "", "Alto II XM", "1K", "contralto2/Disks/games.dsk", "", false);
static const Run BLANK("blank.json", "Blank", "", "", "", "Alto I", "3K", "", "", false);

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

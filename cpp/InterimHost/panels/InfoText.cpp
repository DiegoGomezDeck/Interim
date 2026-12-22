#include "InfoText.hpp"

#include "panels/MarkedText.hpp"
#include "session/SpeedText.hpp"

#include <utility>


static const std::string NO_PACK = "none";
static const std::string RUNNING = "Running";

static const std::vector<std::pair<InfoStyle, std::string>> HOW_TO = {
  { InfoStyle::HEADING, "Mouse" },
  { InfoStyle::TEXT,    "Drag a finger on the screen to move the mouse; a tap clicks RED." },
  { InfoStyle::TEXT,    "RED, YELLOW and BLUE are in the keyboard panel, in the row above its keys: a finger holds each one, several at once, while another drags." },
  { InfoStyle::TEXT,    "A USB or Bluetooth mouse moves it too: left button RED, middle YELLOW, right BLUE, and Option with the left button YELLOW." },
  { InfoStyle::HEADING, "Keyboard" },
  { InfoStyle::TEXT,    "Swipe up from the bottom edge for the Alto's keyboard, or type on a hardware one." },
  { InfoStyle::TEXT,    "Command-V of a hardware keyboard types the text of the clipboard on the Alto, and so does Paste, at the left of the row above the keys." },
  { InfoStyle::TEXT,    "SWAT is the bottom blank key. Abort, right of the space bar, holds left SHIFT and SWAT together, which stops the running program and goes back to the Executive." },
  { InfoStyle::HEADING, "Keyset" },
  { InfoStyle::TEXT,    "Swipe in from the left edge for the keyset's five keys, 0 to 4: a finger holds each one, several at once for a chord, as F5 to F9 of a hardware keyboard do." },
  { InfoStyle::HEADING, "Screen" },
  { InfoStyle::TEXT,    "Pinch it for whole pixels, spread two fingers to fill the page." },
  { InfoStyle::HEADING, "Info" },
  { InfoStyle::TEXT,    "Swipe in from the right edge to read this info whenever the room around the screen hides it, and for the Runs button." }
};

std::vector<InfoLine> InfoText::of(const Run& run) {
  return withHelp(run, "");
}

std::vector<InfoLine> InfoText::withHelp(const Run& run, const std::string& help) {
  std::vector<InfoLine> lines = {
    plain(InfoStyle::NAME, run.name()),
    plain(InfoStyle::DETAILS, run.systemName() + ", " + run.controlRAM() + " control RAM")
  };
  addMarked(&lines, InfoStyle::DESCRIPTION, run.description());
  addMarked(&lines, InfoStyle::HELP, help);
  lines.push_back(plain(InfoStyle::HEADING, "Drives"));
  lines.push_back(plain(InfoStyle::TEXT, drive(0, run.drive0())));
  lines.push_back(plain(InfoStyle::TEXT, drive(1, run.drive1())));
  addCredit(&lines, run.background().credit());
  for (const auto& [style, text] : HOW_TO) {
    lines.push_back(plain(style, text));
  }
  return lines;
}

std::vector<InfoLine> InfoText::of(const Room& room, int machine) {
  const RoomMachine& shown = room.machine(machine);
  if (room.size() == 1) {
    return of(shown.run());
  }
  std::vector<InfoLine> lines = { plain(InfoStyle::NAME, room.name()) };
  addMarked(&lines, InfoStyle::DESCRIPTION, room.description());
  lines.push_back(plain(InfoStyle::NAME, shown.label()));
  for (const InfoLine& line : withHelp(shown.run(), shown.run().help())) {
    lines.push_back(line);
  }
  return lines;
}

std::string InfoText::running() {
  return RUNNING + ".";
}

std::string InfoText::runningAt(const Speed& speed) {
  return RUNNING + " at " + SpeedText::of(speed);
}

std::string InfoText::halted(const std::string& reason, long long cycles) {
  return "Halted at cycle " + std::to_string(cycles) + ": " + reason;
}

InfoLine InfoText::plain(InfoStyle style, const std::string& text) {
  return InfoLine(style, { MarkedRun(text, false) });
}

void InfoText::addMarked(std::vector<InfoLine>* lines, InfoStyle style, const std::string& text) {
  if (!text.empty()) {
    lines->emplace_back(style, MarkedText::runsOf(text));
  }
}

void InfoText::addCredit(std::vector<InfoLine>* lines, const std::string& credit) {
  if (!credit.empty()) {
    lines->push_back(plain(InfoStyle::HEADING, "Background"));
    lines->push_back(plain(InfoStyle::TEXT, credit));
  }
}

std::string InfoText::drive(int unit, const std::string& pack) {
  return "Drive " + std::to_string(unit) + ": " + (pack.empty() ? NO_PACK : pack);
}

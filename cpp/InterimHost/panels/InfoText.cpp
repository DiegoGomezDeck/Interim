#include "InfoText.hpp"

#include "credits/Origins.hpp"
#include "panels/MarkedText.hpp"
#include "session/SpeedText.hpp"


static const std::string NO_PACK = "none";
static const std::string RUNNING = "Running";

std::vector<InfoLine> InfoText::of(const Room& room) {
  std::vector<InfoLine> lines = { plain(InfoStyle::NAME, room.name()) };
  addMarked(&lines, InfoStyle::DESCRIPTION, room.description());
  addCredit(&lines, room.background().credit());
  addOrigins(&lines, Origins::of(room));
  return lines;
}

std::vector<InfoLine> InfoText::ofAlto(const Run& run) {
  std::vector<InfoLine> lines = { plain(InfoStyle::DETAILS, run.systemName() + ", " + run.controlRAM() + " control RAM") };
  addMarked(&lines, InfoStyle::DESCRIPTION, run.description());
  addMarked(&lines, InfoStyle::HELP, run.help());
  lines.push_back(plain(InfoStyle::HEADING, "Drives"));
  lines.push_back(plain(InfoStyle::TEXT, drive(0, run.drive0())));
  lines.push_back(plain(InfoStyle::TEXT, drive(1, run.drive1())));
  return lines;
}

std::string InfoText::off() {
  return "Off.";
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

void InfoText::addOrigins(std::vector<InfoLine>* lines, const std::vector<Origin>& origins) {
  lines->push_back(plain(InfoStyle::HEADING, "Where its packs and PROMs come from"));
  for (const Origin& origin : origins) {
    lines->push_back(plain(InfoStyle::TEXT, origin.name() + ": " + origin.site() + ". " + origin.account()));
  }
}

std::string InfoText::drive(int unit, const std::string& pack) {
  return "Drive " + std::to_string(unit) + ": " + (pack.empty() ? NO_PACK : pack);
}

#include "InfoText.hpp"

#include "MarkedText.hpp"


static const std::string NO_PACK = "none";

std::vector<InfoLine> InfoText::of(const Run& run) {
  std::vector<InfoLine> lines = {
    plain(InfoStyle::NAME, run.name()),
    plain(InfoStyle::DETAILS, run.systemName() + ", " + run.controlRAM() + " control RAM")
  };
  addMarked(&lines, InfoStyle::DESCRIPTION, run.description());
  addMarked(&lines, InfoStyle::HELP, run.help());
  lines.push_back(plain(InfoStyle::HEADING, "Drives"));
  lines.push_back(plain(InfoStyle::TEXT, drive(0, run.drive0())));
  lines.push_back(plain(InfoStyle::TEXT, drive(1, run.drive1())));
  return lines;
}

InfoLine InfoText::plain(InfoStyle style, const std::string& text) {
  return InfoLine(style, { MarkedRun(text, false) });
}

void InfoText::addMarked(std::vector<InfoLine>* lines, InfoStyle style, const std::string& text) {
  if (!text.empty()) {
    lines->emplace_back(style, MarkedText::runsOf(text));
  }
}

std::string InfoText::drive(int unit, const std::string& pack) {
  return "Drive " + std::to_string(unit) + ": " + (pack.empty() ? NO_PACK : pack);
}

#include "InfoText.hpp"

#include "MarkedText.hpp"


std::vector<InfoLine> InfoText::of(const Run& run) {
  std::vector<InfoLine> lines = {
    plain(InfoStyle::NAME, run.name()),
    plain(InfoStyle::DETAILS, run.systemName() + ", " + run.controlRAM() + " control RAM")
  };
  addMarked(&lines, InfoStyle::DESCRIPTION, run.description());
  addMarked(&lines, InfoStyle::HELP, run.help());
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

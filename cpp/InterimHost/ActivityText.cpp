#include "ActivityText.hpp"


std::vector<InfoLine> ActivityText::of(const AltoIIActivity& activity, bool halted) {
  (void) activity;
  return {
    plain(InfoStyle::HEADING, "Hardware activity, per frame"),
    plain(InfoStyle::DETAILS, "Emulator aid: a real Alto has no such lamps"),
    plain(InfoStyle::TEXT, halted ? "Halted" : "Running")
  };
}

InfoLine ActivityText::plain(InfoStyle style, const std::string& text) {
  return InfoLine(style, { MarkedRun(text, false) });
}

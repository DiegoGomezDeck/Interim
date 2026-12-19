#include "InfoLine.hpp"


InfoLine::InfoLine(InfoStyle style, const std::vector<MarkedRun>& runs) :
  _style(style),
  _runs(runs)
{
}

InfoStyle InfoLine::style() const {
  return _style;
}

const std::vector<MarkedRun>& InfoLine::runs() const {
  return _runs;
}

std::string InfoLine::text() const {
  std::string text;
  for (const MarkedRun& run : _runs) {
    text += run.text();
  }
  return text;
}

bool InfoLine::operator==(const InfoLine& other) const {
  return _style == other._style && _runs == other._runs;
}

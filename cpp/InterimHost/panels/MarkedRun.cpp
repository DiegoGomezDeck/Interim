#include "MarkedRun.hpp"


MarkedRun::MarkedRun(const std::string& text, bool isCode) :
  _text(text),
  _mark(isCode ? RunMark::CODE : RunMark::PLAIN)
{
}

const std::string& MarkedRun::text() const {
  return _text;
}

bool MarkedRun::isCode() const {
  return _mark == RunMark::CODE;
}

bool MarkedRun::operator==(const MarkedRun& other) const {
  return _text == other._text && _mark == other._mark;
}

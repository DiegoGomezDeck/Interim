#include "MarkedRun.hpp"


MarkedRun::MarkedRun(const std::string& text, RunMark mark) :
  _text(text),
  _mark(mark)
{
}

MarkedRun::MarkedRun(const std::string& text, bool isCode) :
  MarkedRun(text, isCode ? RunMark::CODE : RunMark::PLAIN)
{
}

MarkedRun MarkedRun::lamp(const std::string& text, bool lit) {
  return MarkedRun(text, lit ? RunMark::LIT_LAMP : RunMark::UNLIT_LAMP);
}

const std::string& MarkedRun::text() const {
  return _text;
}

bool MarkedRun::isCode() const {
  return _mark == RunMark::CODE;
}

bool MarkedRun::isLamp() const {
  return _mark == RunMark::UNLIT_LAMP || _mark == RunMark::LIT_LAMP;
}

bool MarkedRun::isLit() const {
  return _mark == RunMark::LIT_LAMP;
}

bool MarkedRun::operator==(const MarkedRun& other) const {
  return _text == other._text && _mark == other._mark;
}

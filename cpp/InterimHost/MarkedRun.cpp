#include "MarkedRun.hpp"


MarkedRun::MarkedRun(const std::string& text, bool isCode) :
  _text(text),
  _isCode(isCode)
{
}

const std::string& MarkedRun::text() const {
  return _text;
}

bool MarkedRun::isCode() const {
  return _isCode;
}

bool MarkedRun::operator==(const MarkedRun& other) const {
  return _text == other._text && _isCode == other._isCode;
}

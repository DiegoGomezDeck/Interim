#include "ProgramLine.hpp"


const std::string ProgramLine::GOT = " (got ";

ProgramLine::ProgramLine(const std::string& text) :
  _text(text)
{
}

bool ProgramLine::isCheck() const {
  return _text.compare(0, 5, "PASS ") == 0 || _text.compare(0, 5, "FAIL ") == 0;
}

bool ProgramLine::passed() const {
  return _text.compare(0, 5, "PASS ") == 0;
}

std::string ProgramLine::name() const {
  const std::string checked = _text.substr(5);
  const size_t      got     = checked.find(GOT);
  return got == std::string::npos || checked.back() != ')' ? checked : checked.substr(0, got);
}

std::string ProgramLine::got() const {
  const size_t got = _text.rfind(GOT);
  return got == std::string::npos || _text.back() != ')' ? _text : _text.substr(got + GOT.size(), _text.size() - got - GOT.size() - 1);
}

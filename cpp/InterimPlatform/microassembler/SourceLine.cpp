#include "SourceLine.hpp"

#include "microassembler/MicroText.hpp"


SourceLine::SourceLine(int number, const std::string& text) :
  _number(number),
  _text(MicroText::trimmed(text.substr(0, text.find("//"))))
{
}

int SourceLine::number() const {
  return _number;
}

const std::string& SourceLine::text() const {
  return _text;
}

bool SourceLine::isEmpty() const {
  return _text.empty();
}

SourceLine SourceLine::replacing(const std::string& mark, const std::string& replacement) const {
  std::string text = _text;
  for (size_t found = text.find(mark); found != std::string::npos; found = text.find(mark, found + replacement.size())) {
    text.replace(found, mark.size(), replacement);
  }
  return SourceLine(_number, text);
}

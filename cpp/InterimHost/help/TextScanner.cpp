#include "help/TextScanner.hpp"

#include <algorithm>


TextScanner::TextScanner(const std::string& text) :
  _text(text),
  _position(0)
{
}

bool TextScanner::atEnd() const {
  return _position == _text.size();
}

bool TextScanner::skip(const std::string& expected) {
  const bool found = _text.compare(_position, expected.size(), expected) == 0;
  if (found) {
    _position += expected.size();
  }
  return found;
}

std::string TextScanner::upTo(const std::string& mark) {
  const size_t      end    = std::min(_text.find(mark, _position), _text.size());
  const std::string passed = _text.substr(_position, end - _position);
  _position                = end;
  return passed;
}

std::string TextScanner::through(const std::string& mark) {
  const std::string passed = upTo(mark);
  skip(mark);
  return passed;
}

std::string TextScanner::next() {
  _position += 1;
  return _text.substr(_position - 1, 1);
}

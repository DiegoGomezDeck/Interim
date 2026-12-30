#include "RepeatedLines.hpp"

#include "microassembler/MicroText.hpp"
#include "microassembler/MicrocodeError.hpp"

#include <algorithm>
#include <cctype>


static const int NOT_REPEATING = 0;

RepeatedLines::RepeatedLines(const std::vector<SourceLine>& source) :
  _lines(),
  _repeated(),
  _copies(NOT_REPEATING),
  _start(0)
{
  for (const SourceLine& line : source) {
    const std::string first = MicroText::words(line.text())[0];
    if (first == ".repeat") {
      start(line);
    } else if (first == ".end") {
      finish(line);
    } else {
      (isRepeating() ? _repeated : _lines).push_back(line);
    }
  }
  if (isRepeating()) {
    throw MicrocodeError(_start, "a .repeat without its .end");
  }
}

const std::vector<SourceLine>& RepeatedLines::lines() const {
  return _lines;
}

bool RepeatedLines::isRepeating() const {
  return _copies != NOT_REPEATING;
}

void RepeatedLines::start(const SourceLine& line) {
  if (isRepeating()) {
    throw MicrocodeError(line.number(), "a .repeat inside another");
  }
  const std::vector<std::string> words  = MicroText::words(line.text());
  const std::string              copies = words.size() == 2 ? words[1] : "";
  if (copies.empty() || copies.size() > 4 || !std::all_of(copies.begin(), copies.end(), [](unsigned char digit) { return std::isdigit(digit) != 0; }) || std::stoi(copies) == NOT_REPEATING) {
    throw MicrocodeError(line.number(), ".repeat takes a number of copies");
  }
  _copies = std::stoi(copies);
  _start  = line.number();
}

void RepeatedLines::finish(const SourceLine& line) {
  if (!isRepeating()) {
    throw MicrocodeError(line.number(), "an .end without its .repeat");
  }
  for (int copy = 0; copy < _copies; copy++) {
    for (const SourceLine& repeated : _repeated) {
      _lines.push_back(repeated.replacing("##", std::to_string((copy + 1) % _copies)).replacing("#", std::to_string(copy)));
    }
  }
  _repeated.clear();
  _copies = NOT_REPEATING;
}

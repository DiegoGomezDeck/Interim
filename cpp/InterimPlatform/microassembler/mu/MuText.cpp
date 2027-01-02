#include "MuText.hpp"

#include "microassembler/MicrocodeError.hpp"

#include <algorithm>


static const char BRAVO_FORMATTING = '\x1A';
static const char STATEMENT_END    = ';';
static const char DELETE           = '\x7F';

static bool isIgnored(char character) {
  return (unsigned char) character <= ' ' || character == DELETE;
}

MuText::MuText(const std::string& file, const std::string& text) :
  _file(file),
  _statements(),
  _text(),
  _line(1),
  _start(1)
{
  const std::string lines = withLineFeeds(text);
  for (size_t position = 0; position < lines.size(); position++) {
    read(lines[position]);
    if (lines[position] == STATEMENT_END || lines[position] == BRAVO_FORMATTING) {
      position = endOfLine(lines, position) - 1;
    }
  }
  if (!_text.empty()) {
    throw MicrocodeError(place(_start), "a statement with no semicolon");
  }
}

const std::vector<MuStatement>& MuText::statements() const {
  return _statements;
}

std::string MuText::withLineFeeds(const std::string& text) {
  std::string lines;
  for (size_t position = 0; position < text.size(); position++) {
    if (text[position] != '\r') {
      lines += text[position];
    } else if (position + 1 == text.size() || text[position + 1] != '\n') {
      lines += '\n';
    }
  }
  return lines;
}

size_t MuText::endOfLine(const std::string& text, size_t position) {
  return std::min(text.find('\n', position), text.size());
}

void MuText::read(char character) {
  if (character == '\n') {
    _line++;
  } else if (character == STATEMENT_END) {
    finishStatement();
  } else if (!isIgnored(character)) {
    if (_text.empty()) {
      _start = _line;
    }
    _text += character;
  }
}

void MuText::finishStatement() {
  if (!_text.empty()) {
    _statements.push_back(MuStatement(place(_start), _text));
    _text.clear();
  }
}

std::string MuText::place(int line) const {
  return (_file.empty() ? "" : _file + ", ") + "line " + std::to_string(line);
}

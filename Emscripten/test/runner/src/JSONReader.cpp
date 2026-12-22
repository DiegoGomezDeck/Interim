#include "JSONReader.hpp"

#include <cstdlib>
#include <stdexcept>


JSONReader::JSONReader(const std::string& text) :
  _text(text),
  _at(0)
{
}

JSON JSONReader::read(const std::string& text) {
  JSONReader reader(text);
  const JSON value = reader.readValue();
  reader.skipSpaces();
  if (reader._at != text.size()) {
    reader.fail();
  }
  return value;
}

JSON JSONReader::readValue() {
  skipSpaces();
  if (_at >= _text.size()) {
    fail();
  }
  switch (_text[_at]) {
    case '{': return readObject();
    case '[': return readArray();
    case '"': return JSON(readString());
    case 't': return readWord("true", JSON(true));
    case 'f': return readWord("false", JSON(false));
    case 'n': return readWord("null", JSON());
    default:  return readNumber();
  }
}

JSON JSONReader::readObject() {
  JSON object = JSON::object({});
  expect('{');
  if (isAt('}')) {
    return object;
  }
  do {
    skipSpaces();
    const std::string key = readString();
    expect(':');
    object.set(key, readValue());
  } while (isAt(','));
  expect('}');
  return object;
}

JSON JSONReader::readArray() {
  JSON array = JSON::array({});
  expect('[');
  if (isAt(']')) {
    return array;
  }
  do {
    array.add(readValue());
  } while (isAt(','));
  expect(']');
  return array;
}

JSON JSONReader::readNumber() {
  const char* start = _text.c_str() + _at;
  char*       end   = nullptr;
  const double number = std::strtod(start, &end);
  if (end == start) {
    fail();
  }
  _at += static_cast<size_t>(end - start);
  return JSON(number);
}

JSON JSONReader::readWord(const std::string& word, const JSON& value) {
  if (_text.compare(_at, word.size(), word) != 0) {
    fail();
  }
  _at += word.size();
  return value;
}

std::string JSONReader::readString() {
  expect('"');
  std::string text;
  while (_at < _text.size() && _text[_at] != '"') {
    const char character = _text[_at++];
    if (character != '\\') {
      text += character;
      continue;
    }
    if (_at >= _text.size()) {
      fail();
    }
    const char escaped = _text[_at++];
    switch (escaped) {
      case 'b': text += '\b'; break;
      case 'f': text += '\f'; break;
      case 'n': text += '\n'; break;
      case 'r': text += '\r'; break;
      case 't': text += '\t'; break;
      case 'u': text += utf8Of(readUnicodeEscape()); break;
      default:  text += escaped; break;
    }
  }
  expect('"');
  return text;
}

int JSONReader::readUnicodeEscape() {
  int character = 0;
  for (int digit = 0; digit < UNICODE_DIGITS; digit++) {
    character = character * 16 + readHexadecimalDigit();
  }
  if (character >= FIRST_HIGH_SURROGATE && character < FIRST_LOW_SURROGATE && _text.compare(_at, 2, "\\u") == 0) {
    _at += 2;
    const int low = readUnicodeEscape();
    return SUPPLEMENTARY_PLANES + ((character - FIRST_HIGH_SURROGATE) << SURROGATE_BITS) + (low - FIRST_LOW_SURROGATE);
  }
  return character;
}

int JSONReader::readHexadecimalDigit() {
  if (_at >= _text.size()) {
    fail();
  }
  const char digit = _text[_at++];
  if (digit >= '0' && digit <= '9') {
    return digit - '0';
  }
  if (digit >= 'a' && digit <= 'f') {
    return digit - 'a' + 10;
  }
  if (digit >= 'A' && digit <= 'F') {
    return digit - 'A' + 10;
  }
  fail();
}

std::string JSONReader::utf8Of(int character) {
  std::string bytes;
  if (character < 0x80) {
    bytes += static_cast<char>(character);
  }
  else if (character < 0x800) {
    bytes += static_cast<char>(0xC0 | (character >> 6));
    bytes += static_cast<char>(0x80 | (character & 0x3F));
  }
  else if (character < SUPPLEMENTARY_PLANES) {
    bytes += static_cast<char>(0xE0 | (character >> 12));
    bytes += static_cast<char>(0x80 | ((character >> 6) & 0x3F));
    bytes += static_cast<char>(0x80 | (character & 0x3F));
  }
  else {
    bytes += static_cast<char>(0xF0 | (character >> 18));
    bytes += static_cast<char>(0x80 | ((character >> 12) & 0x3F));
    bytes += static_cast<char>(0x80 | ((character >> 6) & 0x3F));
    bytes += static_cast<char>(0x80 | (character & 0x3F));
  }
  return bytes;
}

void JSONReader::skipSpaces() {
  while (_at < _text.size() && (_text[_at] == ' ' || _text[_at] == '\n' || _text[_at] == '\r' || _text[_at] == '\t')) {
    _at++;
  }
}

void JSONReader::expect(char token) {
  skipSpaces();
  if (_at >= _text.size() || _text[_at] != token) {
    fail();
  }
  _at++;
}

bool JSONReader::isAt(char token) {
  skipSpaces();
  if (_at < _text.size() && _text[_at] == token) {
    _at++;
    return true;
  }
  return false;
}

void JSONReader::fail() const {
  throw std::runtime_error("not JSON at character " + std::to_string(_at));
}

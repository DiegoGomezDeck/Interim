#include "FlatJSONObject.hpp"

#include <cctype>
#include <stdexcept>


static const std::string NULL_WORD          = "null";
static const std::string TRUE_WORD          = "true";
static const std::string FALSE_WORD         = "false";
static const std::string HEXADECIMAL_DIGITS = "0123456789abcdef";
static const int         UNICODE_DIGITS     = 4;
static const char        FIRST_PRINTABLE    = ' ';

FlatJSONObject::FlatJSONObject(const std::string& json) :
  _json(json),
  _element(false),
  _at(0),
  _texts(),
  _nulls(),
  _booleans(),
  _lists()
{
  readObject();
  expectTheEnd();
}

FlatJSONObject::FlatJSONObject(const std::string& json, size_t at) :
  _json(json),
  _element(true),
  _at(at),
  _texts(),
  _nulls(),
  _booleans(),
  _lists()
{
  readObject();
}

void FlatJSONObject::readObject() {
  skipWhitespace();
  expect('{');
  skipWhitespace();
  if (isAt('}')) {
    _at++;
  }
  else {
    readMember();
  }
}

void FlatJSONObject::expectTheEnd() {
  skipWhitespace();
  if (!isAtEnd()) {
    refuse("expected the end");
  }
}

void FlatJSONObject::readMember() {
  skipWhitespace();
  const std::string key = readString();
  skipWhitespace();
  expect(':');
  skipWhitespace();
  readValue(key);
  skipWhitespace();
  if (isAt(',')) {
    _at++;
    readMember();
  }
  else if (isAt('}')) {
    _at++;
  }
  else {
    refuse("expected , or }");
  }
}

void FlatJSONObject::readValue(const std::string& key) {
  forget(key);
  if (isAt('"')) {
    _texts[key] = readString();
  }
  else if (isAtWord(NULL_WORD)) {
    _at += NULL_WORD.size();
    _nulls.insert(key);
  }
  else if (isAtWord(TRUE_WORD)) {
    _at += TRUE_WORD.size();
    _booleans[key] = true;
  }
  else if (isAtWord(FALSE_WORD)) {
    _at += FALSE_WORD.size();
    _booleans[key] = false;
  }
  else if (_element) {
    refuse("expected a string, true, false or null");
  }
  else if (isAt('[')) {
    readList(key);
  }
  else {
    refuse("expected a string, true, false, null or a list");
  }
}

void FlatJSONObject::readList(const std::string& key) {
  std::vector<FlatJSONObject>& list = _lists[key];
  expect('[');
  skipWhitespace();
  if (isAt(']')) {
    _at++;
  }
  else {
    readElement(list);
  }
}

void FlatJSONObject::readElement(std::vector<FlatJSONObject>& list) {
  skipWhitespace();
  list.push_back(FlatJSONObject(_json, _at));
  _at = list.back()._at;
  skipWhitespace();
  if (isAt(',')) {
    _at++;
    readElement(list);
  }
  else if (isAt(']')) {
    _at++;
  }
  else {
    refuse("expected , or ]");
  }
}

void FlatJSONObject::forget(const std::string& key) {
  _texts.erase(key);
  _nulls.erase(key);
  _booleans.erase(key);
  _lists.erase(key);
}

std::string FlatJSONObject::readString() {
  expect('"');
  std::string text;
  while (!isAt('"')) {
    if (isAtEnd()) {
      refuse("the text does not end");
    }
    if (isAt('\\')) {
      readEscape(text);
    }
    else if ((unsigned char) _json[_at] < FIRST_PRINTABLE) {
      refuse("a control character in a string");
    }
    else {
      text += _json[_at];
      _at++;
    }
  }
  _at++;
  return text;
}

void FlatJSONObject::readEscape(std::string& text) {
  const size_t escape = _at;
  _at++;
  const char code = isAtEnd() ? '\\' : _json[_at];
  _at++;
  switch (code) {
    case '"':
    case '\\':
    case '/':
      text += code;
      break;
    case 'b':
      text += '\b';
      break;
    case 'f':
      text += '\f';
      break;
    case 'n':
      text += '\n';
      break;
    case 'r':
      text += '\r';
      break;
    case 't':
      text += '\t';
      break;
    case 'u':
      appendUTF8(text, readHexadecimal());
      break;
    default:
      refuseAt(std::string("unknown escape \\") + code, escape);
  }
}

unsigned int FlatJSONObject::readHexadecimal() {
  const size_t digits    = _at;
  unsigned int character = 0;
  for (int digit = 0; digit < UNICODE_DIGITS; digit++) {
    const size_t value = isAtEnd() ? std::string::npos : HEXADECIMAL_DIGITS.find((char) tolower(_json[_at]));
    if (value == std::string::npos) {
      refuseAt("expected 4 hexadecimal digits", digits);
    }
    character = character * 16 + (unsigned int) value;
    _at++;
  }
  return character;
}

void FlatJSONObject::appendUTF8(std::string& text, unsigned int character) {
  if (character < 0x80) {
    text += (char) character;
  }
  else if (character < 0x800) {
    text += (char) (0xC0 | (character >> 6));
    text += (char) (0x80 | (character & 0x3F));
  }
  else {
    text += (char) (0xE0 | (character >> 12));
    text += (char) (0x80 | ((character >> 6) & 0x3F));
    text += (char) (0x80 | (character & 0x3F));
  }
}

void FlatJSONObject::expect(char token) {
  if (!isAt(token)) {
    refuse(std::string("expected ") + token);
  }
  _at++;
}

bool FlatJSONObject::isAt(char token) const {
  return !isAtEnd() && _json[_at] == token;
}

bool FlatJSONObject::isAtWord(const std::string& word) const {
  return _json.compare(_at, word.size(), word) == 0;
}

bool FlatJSONObject::isAtEnd() const {
  return _at >= _json.size();
}

void FlatJSONObject::skipWhitespace() {
  while (isAt(' ') || isAt('\t') || isAt('\n') || isAt('\r')) {
    _at++;
  }
}

void FlatJSONObject::refuse(const std::string& reason) const {
  refuseAt(reason, _at);
}

void FlatJSONObject::refuseAt(const std::string& reason, size_t at) const {
  throw std::invalid_argument(reason + " at character " + std::to_string(at + 1));
}

bool FlatJSONObject::has(const std::string& key) const {
  return _texts.count(key) > 0 || isNull(key) || isBoolean(key) || isList(key);
}

bool FlatJSONObject::isNull(const std::string& key) const {
  return _nulls.count(key) > 0;
}

bool FlatJSONObject::isBoolean(const std::string& key) const {
  return _booleans.count(key) > 0;
}

bool FlatJSONObject::boolean(const std::string& key) const {
  return _booleans.at(key);
}

const std::string& FlatJSONObject::text(const std::string& key) const {
  return _texts.at(key);
}

std::string FlatJSONObject::textOr(const std::string& key, const std::string& otherwise) const {
  if (_texts.count(key) == 0 || _texts.at(key).empty()) {
    return otherwise;
  }
  return _texts.at(key);
}

bool FlatJSONObject::isList(const std::string& key) const {
  return _lists.count(key) > 0;
}

const std::vector<FlatJSONObject>& FlatJSONObject::list(const std::string& key) const {
  return _lists.at(key);
}

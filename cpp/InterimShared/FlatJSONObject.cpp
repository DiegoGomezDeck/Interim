#include "FlatJSONObject.hpp"

#include "SharedConversions.hpp"

#include <stdexcept>


const std::string FlatJSONObject::NULL_WORD                    = "null";
const std::string FlatJSONObject::TRUE_WORD                    = "true";
const std::string FlatJSONObject::FALSE_WORD                   = "false";
const std::string FlatJSONObject::LOWERCASE_HEXADECIMAL_DIGITS = "0123456789abcdef";
const std::string FlatJSONObject::UPPERCASE_HEXADECIMAL_DIGITS = "0123456789ABCDEF";
const std::string FlatJSONObject::A_LIST                       = "a list";
const std::string FlatJSONObject::AN_OBJECT                    = "an object";
const std::string FlatJSONObject::MEMBER_SEPARATOR             = ",";

FlatJSONObject::FlatJSONObject(const std::string& json) :
  _json(json),
  _at(0),
  _firstMember(0),
  _texts(),
  _nulls(),
  _booleans(),
  _lists(),
  _textLists(),
  _objects(),
  _starts(),
  _ends()
{
  readObject();
  expectTheEnd();
}

FlatJSONObject::FlatJSONObject(const std::string& json, int at) :
  _json(json),
  _at(at),
  _firstMember(at),
  _texts(),
  _nulls(),
  _booleans(),
  _lists(),
  _textLists(),
  _objects(),
  _starts(),
  _ends()
{
  readObject();
}

void FlatJSONObject::readObject() {
  skipWhitespace();
  expect('{');
  _firstMember = _at;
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
  _starts[key] = _at;
  readValue(key);
  _ends[key] = _at;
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
    skip(NULL_WORD);
    _nulls[key] = true;
  }
  else if (isAtWord(TRUE_WORD)) {
    skip(TRUE_WORD);
    _booleans[key] = true;
  }
  else if (isAtWord(FALSE_WORD)) {
    skip(FALSE_WORD);
    _booleans[key] = false;
  }
  else if (isAt('[')) {
    readList(key);
  }
  else if (isAt('{')) {
    _objects[key].push_back(readElement());
  }
  else {
    refuse("expected a string, true, false, null, an object or a list");
  }
}

void FlatJSONObject::readList(const std::string& key) {
  expect('[');
  skipWhitespace();
  if (isAt(']')) {
    _at++;
    _lists[key] = std::vector<FlatJSONObject>();
  }
  else if (isAt('"')) {
    _textLists[key] = readTexts();
  }
  else {
    _lists[key] = readElements();
  }
}

std::vector<FlatJSONObject> FlatJSONObject::readElements() {
  std::vector<FlatJSONObject> elements;
  bool                        more = true;
  while (more) {
    skipWhitespace();
    elements.push_back(readElement());
    more = readsAnotherElement();
  }
  return elements;
}

FlatJSONObject FlatJSONObject::readElement() {
  const FlatJSONObject element(_json, _at);
  _at = element._at;
  return element;
}

std::vector<std::string> FlatJSONObject::readTexts() {
  std::vector<std::string> texts;
  bool                     more = true;
  while (more) {
    skipWhitespace();
    texts.push_back(readString());
    more = readsAnotherElement();
  }
  return texts;
}

bool FlatJSONObject::readsAnotherElement() {
  skipWhitespace();
  const bool another = isAt(',');
  if (!another && !isAt(']')) {
    refuse("expected , or ]");
  }
  _at++;
  return another;
}

void FlatJSONObject::forget(const std::string& key) {
  _texts.erase(key);
  _nulls.erase(key);
  _booleans.erase(key);
  _lists.erase(key);
  _textLists.erase(key);
  _objects.erase(key);
}

std::string FlatJSONObject::readString() {
  expect('"');
  std::string text;
  while (!isAt('"')) {
    if (isAtEnd()) {
      refuse("the text does not end");
    }
    if (isAt('\\')) {
      text += readEscape();
    }
    else if (SharedConversions::isControl(current())) {
      refuse("a control character in a string");
    }
    else {
      text += current();
      _at++;
    }
  }
  _at++;
  return text;
}

std::string FlatJSONObject::readEscape() {
  const int escape = _at;
  _at++;
  const char code = isAtEnd() ? '\\' : current();
  _at++;
  std::string text;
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
      text += utf8Of(readHexadecimal());
      break;
    default:
      refuseAt(std::string("unknown escape \\") + code, escape);
  }
  return text;
}

int FlatJSONObject::readHexadecimal() {
  const int digits    = _at;
  int       character = 0;
  for (int digit = 0; digit < UNICODE_DIGITS; digit++) {
    const int value = isAtEnd() ? NOT_HEXADECIMAL : hexadecimalValueOf(current());
    if (value == NOT_HEXADECIMAL) {
      refuseAt("expected 4 hexadecimal digits", digits);
    }
    character = character * 16 + value;
    _at++;
  }
  return character;
}

int FlatJSONObject::hexadecimalValueOf(char digit) {
  const size_t lowercase = LOWERCASE_HEXADECIMAL_DIGITS.find(digit);
  if (lowercase != std::string::npos) {
    return SharedConversions::toInt(lowercase);
  }
  const size_t uppercase = UPPERCASE_HEXADECIMAL_DIGITS.find(digit);
  if (uppercase != std::string::npos) {
    return SharedConversions::toInt(uppercase);
  }
  return NOT_HEXADECIMAL;
}

std::string FlatJSONObject::utf8Of(int character) {
  std::string text;
  if (character < 0x80) {
    text += SharedConversions::charOf(character);
  }
  else if (character < 0x800) {
    text += SharedConversions::charOf(0xC0 | (character >> 6));
    text += SharedConversions::charOf(0x80 | (character & 0x3F));
  }
  else {
    text += SharedConversions::charOf(0xE0 | (character >> 12));
    text += SharedConversions::charOf(0x80 | ((character >> 6) & 0x3F));
    text += SharedConversions::charOf(0x80 | (character & 0x3F));
  }
  return text;
}

void FlatJSONObject::expect(char token) {
  if (!isAt(token)) {
    refuse(std::string("expected ") + token);
  }
  _at++;
}

bool FlatJSONObject::isAt(char token) const {
  return !isAtEnd() && current() == token;
}

bool FlatJSONObject::isAtWord(const std::string& word) const {
  return _json.compare(SharedConversions::toIndex(_at), word.size(), word) == 0;
}

bool FlatJSONObject::isAtEnd() const {
  return _at >= length();
}

char FlatJSONObject::current() const {
  return _json[SharedConversions::toIndex(_at)];
}

int FlatJSONObject::length() const {
  return SharedConversions::toInt(_json.size());
}

void FlatJSONObject::skip(const std::string& word) {
  _at += SharedConversions::toInt(word.size());
}

void FlatJSONObject::skipWhitespace() {
  while (isAt(' ') || isAt('\t') || isAt('\n') || isAt('\r')) {
    _at++;
  }
}

void FlatJSONObject::refuse(const std::string& reason) const {
  refuseAt(reason, _at);
}

void FlatJSONObject::refuseAt(const std::string& reason, int at) const {
  throw std::invalid_argument(reason + " at character " + std::to_string(at + 1));
}

bool FlatJSONObject::has(const std::string& key) const {
  return _texts.count(key) > 0 || isNull(key) || isBoolean(key) || isList(key) || isTextList(key) || isObject(key);
}

bool FlatJSONObject::isNull(const std::string& key) const {
  return _nulls.count(key) > 0;
}

bool FlatJSONObject::isBoolean(const std::string& key) const {
  return _booleans.count(key) > 0;
}

bool FlatJSONObject::flag(const std::string& key) const {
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

bool FlatJSONObject::isTextList(const std::string& key) const {
  return _textLists.count(key) > 0;
}

const std::vector<std::string>& FlatJSONObject::textList(const std::string& key) const {
  return _textLists.at(key);
}

bool FlatJSONObject::isObject(const std::string& key) const {
  return _objects.count(key) > 0;
}

const FlatJSONObject& FlatJSONObject::object(const std::string& key) const {
  return _objects.at(key)[0];
}

bool FlatJSONObject::hasText(const std::string& key) const {
  return _texts.count(key) > 0 && !_texts.at(key).empty();
}

std::string FlatJSONObject::said(const std::string& key) const {
  if (isList(key) || isTextList(key)) {
    return A_LIST;
  }
  if (isObject(key)) {
    return AN_OBJECT;
  }
  if (isNull(key)) {
    return NULL_WORD;
  }
  if (isBoolean(key)) {
    return flag(key) ? TRUE_WORD : FALSE_WORD;
  }
  return quoted(text(key));
}

std::string FlatJSONObject::quoted(const std::string& text) {
  return "\"" + text + "\"";
}

std::string FlatJSONObject::with(const std::string& key, const std::string& value) const {
  const int start = has(key) ? _starts.at(key) : _firstMember;
  const int end   = has(key) ? _ends.at(key) : _firstMember;
  const std::string member    = has(key) ? value : quoted(key) + ": " + value;
  const std::string separator = has(key) || _starts.empty() ? "" : MEMBER_SEPARATOR;
  return _json.substr(0, SharedConversions::toIndex(start)) + member + separator + _json.substr(SharedConversions::toIndex(end));
}

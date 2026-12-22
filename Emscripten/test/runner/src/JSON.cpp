#include "JSON.hpp"

#include "JSONReader.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <stdexcept>


static const double LARGEST_WHOLE_WRITTEN_WHOLE = 1e21;
static const int    MOST_SIGNIFICANT_DIGITS     = 17;
static const int    FIRST_PRINTABLE             = 0x20;

JSON::JSON(Kind kind) :
  _kind(kind),
  _boolean(false),
  _number(0)
{
}

JSON::JSON() :
  JSON(Kind::NULL_VALUE)
{
}

JSON::JSON(bool boolean) :
  JSON(Kind::BOOLEAN)
{
  _boolean = boolean;
}

JSON::JSON(int number) :
  JSON(static_cast<double>(number))
{
}

JSON::JSON(long long number) :
  JSON(static_cast<double>(number))
{
}

JSON::JSON(size_t number) :
  JSON(static_cast<double>(number))
{
}

JSON::JSON(double number) :
  JSON(Kind::NUMBER)
{
  _number = number;
}

JSON::JSON(const char* text) :
  JSON(std::string(text))
{
}

JSON::JSON(const std::string& text) :
  JSON(Kind::STRING)
{
  _string = text;
}

JSON JSON::array(std::initializer_list<JSON> items) {
  return array(std::vector<JSON>(items));
}

JSON JSON::array(const std::vector<JSON>& items) {
  JSON array(Kind::ARRAY);
  array._items = items;
  return array;
}

JSON JSON::object(std::initializer_list<std::pair<std::string, JSON>> members) {
  JSON object(Kind::OBJECT);
  for (const auto& member : members) {
    object.set(member.first, member.second);
  }
  return object;
}

JSON JSON::parse(const std::string& text) {
  return JSONReader::read(text);
}

JSON::Kind JSON::kind() const {
  return _kind;
}

bool JSON::isNull() const {
  return _kind == Kind::NULL_VALUE;
}

bool JSON::asBoolean() const {
  return _kind == Kind::BOOLEAN && _boolean;
}

double JSON::asNumber() const {
  return _number;
}

const std::string& JSON::asString() const {
  return _string;
}

size_t JSON::size() const {
  return _items.size();
}

const JSON& JSON::operator[](size_t index) const {
  static const JSON NOTHING;
  return index < _items.size() && _kind == Kind::ARRAY ? _items[index] : NOTHING;
}

const std::vector<JSON>& JSON::items() const {
  return _items;
}

const std::vector<std::string>& JSON::keys() const {
  return _keys;
}

bool JSON::has(const std::string& key) const {
  for (const std::string& each : _keys) {
    if (each == key) {
      return true;
    }
  }
  return false;
}

const JSON& JSON::operator[](const std::string& key) const {
  static const JSON NOTHING;
  for (size_t index = 0; index < _keys.size(); index++) {
    if (_keys[index] == key) {
      return _items[index];
    }
  }
  return NOTHING;
}

void JSON::add(const JSON& item) {
  _items.push_back(item);
}

void JSON::set(const std::string& key, const JSON& value) {
  for (size_t index = 0; index < _keys.size(); index++) {
    if (_keys[index] == key) {
      _items[index] = value;
      return;
    }
  }
  _keys.push_back(key);
  _items.push_back(value);
}

std::string JSON::stringify() const {
  std::string text;
  writeOn(text);
  return text;
}

void JSON::writeOn(std::string& text) const {
  switch (_kind) {
    case Kind::NULL_VALUE:
      text += "null";
      break;
    case Kind::BOOLEAN:
      text += _boolean ? "true" : "false";
      break;
    case Kind::NUMBER:
      text += numberText(_number);
      break;
    case Kind::STRING:
      writeString(_string, text);
      break;
    case Kind::ARRAY:
      text += '[';
      for (size_t index = 0; index < _items.size(); index++) {
        text += index == 0 ? "" : ",";
        _items[index].writeOn(text);
      }
      text += ']';
      break;
    case Kind::OBJECT:
      text += '{';
      for (size_t index = 0; index < _keys.size(); index++) {
        text += index == 0 ? "" : ",";
        writeString(_keys[index], text);
        text += ':';
        _items[index].writeOn(text);
      }
      text += '}';
      break;
  }
}

void JSON::writeString(const std::string& text, std::string& on) {
  on += '"';
  for (const char character : text) {
    switch (character) {
      case '"':  on += "\\\""; break;
      case '\\': on += "\\\\"; break;
      case '\b': on += "\\b"; break;
      case '\f': on += "\\f"; break;
      case '\n': on += "\\n"; break;
      case '\r': on += "\\r"; break;
      case '\t': on += "\\t"; break;
      default:
        if (static_cast<unsigned char>(character) < FIRST_PRINTABLE) {
          char escape[8];
          std::snprintf(escape, sizeof escape, "\\u%04x", static_cast<unsigned char>(character));
          on += escape;
        }
        else {
          on += character;
        }
    }
  }
  on += '"';
}

std::string JSON::numberText(double number) {
  if (std::isnan(number) || std::isinf(number)) {
    return "null";
  }
  char digits[32];
  if (number == std::floor(number) && std::fabs(number) < LARGEST_WHOLE_WRITTEN_WHOLE) {
    std::snprintf(digits, sizeof digits, "%.0f", number);
    return digits;
  }
  for (int precision = 1; precision <= MOST_SIGNIFICANT_DIGITS; precision++) {
    std::snprintf(digits, sizeof digits, "%.*g", precision, number);
    if (std::strtod(digits, nullptr) == number) {
      break;
    }
  }
  return digits;
}

bool JSON::operator==(const JSON& other) const {
  if (_kind != other._kind) {
    return false;
  }
  switch (_kind) {
    case Kind::NULL_VALUE: return true;
    case Kind::BOOLEAN:    return _boolean == other._boolean;
    case Kind::NUMBER:     return _number == other._number;
    case Kind::STRING:     return _string == other._string;
    case Kind::ARRAY:      return _items == other._items;
    case Kind::OBJECT:     return _keys == other._keys && _items == other._items;
  }
  return false;
}

bool JSON::operator!=(const JSON& other) const {
  return !(*this == other);
}

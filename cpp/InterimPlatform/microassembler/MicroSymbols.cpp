#include "MicroSymbols.hpp"

#include "microassembler/MicroText.hpp"
#include "words/Word16.hpp"

#include <cctype>
#include <stdexcept>
#include <vector>


MicroSymbols::MicroSymbols() :
  _constants(),
  _registers()
{
  _registers["M"] = M;
}

void MicroSymbols::requireNew(const std::string& name) const {
  if (!MicroText::isName(name)) {
    throw std::invalid_argument(name + " is not a name");
  }
  if (_constants.count(name) != 0 || _registers.count(name) != 0) {
    throw std::invalid_argument(name + " has a meaning already");
  }
}

void MicroSymbols::defineConstant(const std::string& name, const std::string& expression) {
  requireNew(name);
  _constants[name] = valueOf(expression);
}

void MicroSymbols::defineRegister(const std::string& name, const std::string& expression) {
  requireNew(name);
  const int number = valueOf(expression);
  if (number < 0 || number >= REGISTERS || number == M) {
    throw std::invalid_argument("no register for " + name);
  }
  for (const std::pair<const std::string, int>& other : _registers) {
    if (other.second == number) {
      throw std::invalid_argument(name + " would share its register with " + other.first);
    }
  }
  _registers[name] = number;
}

bool MicroSymbols::isRegister(const std::string& name) const {
  return _registers.count(name) != 0;
}

int MicroSymbols::registerNumber(const std::string& name) const {
  return _registers.at(name);
}

unsigned short MicroSymbols::constant(const std::string& text) const {
  const int value = term(text);
  if (value < 0 || value > Word16::ALL_ONES) {
    throw std::invalid_argument(text + " does not fit in a word");
  }
  return Word16::fromInt(value);
}

int MicroSymbols::valueOf(const std::string& expression) const {
  const std::vector<std::string> words = MicroText::words(expression);
  if (words.size() % 2 == 0) {
    throw std::invalid_argument("no value for " + expression);
  }
  int value = term(words[0]);
  for (size_t word = 1; word < words.size(); word += 2) {
    if (words[word] != "+" && words[word] != "-") {
      throw std::invalid_argument("no value for " + expression);
    }
    value += words[word] == "+" ? term(words[word + 1]) : -term(words[word + 1]);
  }
  return value;
}

int MicroSymbols::term(const std::string& text) const {
  const std::map<std::string, int>::const_iterator found = _constants.find(text);
  if (found != _constants.end()) {
    return found->second;
  }
  if (text.empty() || std::isdigit((unsigned char) text[0]) == 0) {
    throw std::invalid_argument("unknown name " + text);
  }
  return number(text);
}

int MicroSymbols::number(const std::string& text) {
  const bool        octal  = text.back() == 'B';
  const std::string digits = octal ? text.substr(0, text.size() - 1) : text;
  size_t            read   = 0;
  const int         value  = std::stoi(digits, &read, octal ? 8 : 10);
  if (read != digits.size()) {
    throw std::invalid_argument(text + " is not a number");
  }
  return value;
}

#include "Conversions.hpp"

#include "words/Word16.hpp"


unsigned int Conversions::toUnsignedInt(int value) {
  return (unsigned int) value;
}

int Conversions::toInt(unsigned int value) {
  return (int) value;
}

unsigned short Conversions::toUnsignedShort(int value) {
  return (unsigned short) (value & Word16::MASK);
}

unsigned short Conversions::lowWordOf(long long value) {
  return (unsigned short) (value & Word16::MASK);
}

int Conversions::lowIntOf(long long value) {
  return (int) value;
}

int Conversions::lengthOf(const std::string& text) {
  return (int) text.length();
}

int Conversions::codeAt(const std::string& text, int index) {
  return (unsigned char) text[(size_t) index];
}

char Conversions::characterOf(int code) {
  return (char) code;
}

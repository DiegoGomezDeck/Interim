#include "SharedConversions.hpp"


size_t SharedConversions::toIndex(int value) {
  return (size_t) value;
}

int SharedConversions::toInt(size_t value) {
  return (int) value;
}

unsigned char SharedConversions::toByte(int value) {
  return (unsigned char) value;
}

int SharedConversions::truncated(double value) {
  return (int) value;
}

double SharedConversions::toDouble(long long value) {
  return (double) value;
}

float SharedConversions::toFloat(double value) {
  return (float) value;
}

bool SharedConversions::isControl(char character) {
  return character >= 0 && character < FIRST_PRINTABLE;
}

char SharedConversions::charOf(int code) {
  return (char) code;
}

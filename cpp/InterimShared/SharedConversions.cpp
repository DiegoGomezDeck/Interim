#include "SharedConversions.hpp"


size_t SharedConversions::toIndex(int value) {
  return (size_t) value;
}

int SharedConversions::toInt(size_t value) {
  return (int) value;
}

int SharedConversions::truncated(double value) {
  return (int) value;
}

double SharedConversions::toDouble(long long value) {
  return (double) value;
}

int SharedConversions::codeOf(char character) {
  return (unsigned char) character;
}

char SharedConversions::charOf(int code) {
  return (char) code;
}

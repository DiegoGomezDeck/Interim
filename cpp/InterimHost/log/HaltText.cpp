#include "HaltText.hpp"


std::string HaltText::of(const std::string& alto, const std::string& reason, long long cycles) {
  return alto + " halted at cycle " + std::to_string(cycles) + ": " + reason;
}

#include "PowerOffQuestion.hpp"


static const std::string POWER_OFF     = "Power off";
static const std::string SPACE         = " ";
static const std::string QUESTION_MARK = "?";
static const std::string WARNING       = "Whatever it has in memory is lost. Its disks stay as they are.";

std::string PowerOffQuestion::question(const std::string& alto) {
  return POWER_OFF + SPACE + alto + QUESTION_MARK;
}

std::string PowerOffQuestion::warning() {
  return WARNING;
}

std::string PowerOffQuestion::confirmation() {
  return POWER_OFF;
}

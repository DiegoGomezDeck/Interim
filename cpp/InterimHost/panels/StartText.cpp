#include "StartText.hpp"


static const std::string FROM_SCRATCH  = "Start from scratch";
static const std::string ABOUT_SCRATCH = "Every Alto starts from its disks, and you type the commands of the help.";
static const std::string SNAPSHOTS     = "Or start from a snapshot";

std::string StartText::fromScratch() {
  return FROM_SCRATCH;
}

std::string StartText::aboutScratch() {
  return ABOUT_SCRATCH;
}

std::string StartText::snapshots() {
  return SNAPSHOTS;
}

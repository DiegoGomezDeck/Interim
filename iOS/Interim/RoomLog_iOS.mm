#import "RoomLog_iOS.hpp"

#include "session/SpeedText.hpp"

#include <cmath>
#include <os/log.h>


static const char* const PREFIX = "Interim room: ";
static const char* const MILLIS = " ms";

void RoomLog_iOS::log(const std::string& line) {
  os_log(OS_LOG_DEFAULT, "%{public}s", line.c_str());
}

std::string RoomLog_iOS::lineForWait(double millis) {
  return std::string(PREFIX) + "the screen and the input waited for the Altos " + std::to_string(std::lround(millis)) + MILLIS;
}

std::string RoomLog_iOS::lineForReady(const std::string& alto, double millis) {
  return PREFIX + alto + " read its packs and is ready in " + std::to_string(std::lround(millis)) + MILLIS;
}

std::string RoomLog_iOS::lineForSpeed(const std::string& alto, const Speed& speed) {
  return PREFIX + alto + " is late: " + SpeedText::withFrameTime(speed);
}

void RoomLog_iOS::hostWaited(double millis) {
  log(lineForWait(millis));
}

void RoomLog_iOS::ready(const std::string& alto, double millis) {
  log(lineForReady(alto, millis));
}

void RoomLog_iOS::ran(const std::string& alto, const Speed& speed) {
  if (speed.isBelowRealTime()) {
    log(lineForSpeed(alto, speed));
  }
}

#include "LogText.hpp"

#include "log/HaltText.hpp"
#include "room/SearchedText.hpp"
#include "session/SpeedText.hpp"
#include "SharedMath.hpp"
#include "TextPrefix.hpp"


static const std::string PREFIX            = "Interim: ";
static const std::string MILLIS            = " ms";
static const double      MILLIS_PER_SECOND = 1000;

std::string LogText::of(const std::string& event) {
  return PREFIX + event;
}

std::string LogText::quoted(const std::string& name) {
  return "\"" + name + "\"";
}

std::string LogText::rounded(double number) {
  return std::to_string(SharedMath::roundToInt(number));
}

std::string LogText::version(const std::string& version) {
  const std::string line = TextPrefix::upTo(version, version.find('\n'));
  return of(line.empty() ? line : SearchedText::folded(line.substr(0, 1)) + line.substr(1));
}

std::string LogText::starts(const Room& room, const std::string& start) {
  return of("room " + quoted(room.name()) + " starts, " + std::to_string(room.size()) + (room.size() == 1 ? " Alto" : " Altos") + ", from " + start);
}

std::string LogText::startsFromScratch(const Room& room) {
  return starts(room, "scratch");
}

std::string LogText::startsFromSnapshot(const Room& room, const std::string& snapshot) {
  return starts(room, "the snapshot " + quoted(snapshot));
}

std::string LogText::notStarted(const std::string& reason) {
  return of("room not started: " + reason);
}

std::string LogText::ready(const std::string& alto, double millis) {
  return of(alto + " is ready in " + rounded(millis) + MILLIS);
}

std::string LogText::slow(const Speed& speed) {
  return of("room is slow: " + SpeedText::ratio(speed) + " real time");
}

std::string LogText::backToRealTime(double slowMillis) {
  return of("room is back to real time after " + rounded(slowMillis / MILLIS_PER_SECOND) + " s");
}

std::string LogText::halted(const std::string& alto, const std::string& reason, long long cycles) {
  return of(HaltText::of(alto, reason, cycles));
}

std::string LogText::hostWaited(double millis) {
  return of("the screen and the input waited for the Altos " + rounded(millis) + MILLIS);
}

std::string LogText::snapshotSaved(const std::string& snapshot) {
  return of("snapshot " + quoted(snapshot) + " saved");
}

std::string LogText::snapshotNotSaved(const std::string& reason) {
  return of("snapshot not saved: " + reason);
}

std::string LogText::snapshotRefused(const std::string& snapshot, const std::string& reason) {
  return of("snapshot " + quoted(snapshot) + " refused: " + reason);
}

std::string LogText::peerJoined(const std::string& address) {
  return of("peer " + address + " joined the cable");
}

std::string LogText::peerLeft(const std::string& address) {
  return of("peer " + address + " left the cable");
}

std::string LogText::couldNotSendTo(const std::string& peer) {
  return of("could not send a packet to " + peer);
}

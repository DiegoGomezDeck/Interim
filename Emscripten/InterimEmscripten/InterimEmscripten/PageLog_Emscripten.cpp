#include "PageLog_Emscripten.hpp"

#include "RoomJSON.hpp"
#include "log/LogText.hpp"
#include "session/Speed.hpp"


static const int    NO_FRAMES       = 0;
static const double NO_FRAME_MILLIS = 0;

PageLog_Emscripten::PageLog_Emscripten() :
  _sink(),
  _browser(),
  _clock(&_browser),
  _startMillis(0),
  _room()
{
}

void PageLog_Emscripten::version(const std::string& version) {
  _sink.write(LogText::version(version));
}

void PageLog_Emscripten::enter(const Room& room) {
  _room = std::make_unique<RoomLog>(room, &_clock, &_sink);
  startsAgain();
}

void PageLog_Emscripten::startsFromScratch(const std::string& roomFile, const std::string& roomText) {
  const Room room = RoomJSON::read(roomFile, roomText);
  _sink.write(LogText::startsFromScratch(room));
  enter(room);
}

void PageLog_Emscripten::startsFromSnapshot(const std::string& roomFile, const std::string& roomText, const std::string& snapshot) {
  const Room room = RoomJSON::read(roomFile, roomText);
  _sink.write(LogText::startsFromSnapshot(room, snapshot));
  enter(room);
}

void PageLog_Emscripten::startsAgain() {
  _startMillis = _browser.nowMillis();
}

void PageLog_Emscripten::notStarted(const std::string& reason) {
  _sink.write(LogText::notStarted(reason));
}

void PageLog_Emscripten::ready(int machine) {
  _room->ready(machine, _browser.nowMillis() - _startMillis);
}

void PageLog_Emscripten::ran(int machine, double cycles, double millis) {
  _room->ran(machine, Speed((long long) cycles, millis, NO_FRAMES, NO_FRAME_MILLIS));
}

void PageLog_Emscripten::halted(int machine, const std::string& reason, double cycles) {
  _room->halted(machine, reason, (long long) cycles);
}

void PageLog_Emscripten::powered(int machine, bool on) {
  _room->powered(machine, on);
}

void PageLog_Emscripten::pause() {
  _clock.pause();
}

void PageLog_Emscripten::resume() {
  _clock.resume();
}

void PageLog_Emscripten::snapshotSaved(const std::string& snapshot) {
  _sink.write(LogText::snapshotSaved(snapshot));
}

void PageLog_Emscripten::snapshotNotSaved(const std::string& reason) {
  _sink.write(LogText::snapshotNotSaved(reason));
}

void PageLog_Emscripten::snapshotRefused(const std::string& snapshot, const std::string& reason) {
  _sink.write(LogText::snapshotRefused(snapshot, reason));
}

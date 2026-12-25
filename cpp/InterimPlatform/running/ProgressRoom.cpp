#include "ProgressRoom.hpp"

#include <algorithm>
#include <iomanip>


ProgressRoom::ProgressRoom(OperatedRoom* room, long long cycles, std::ostream& out) :
  _room(room),
  _cycles(cycles),
  _out(out),
  _ran(0),
  _reports(0)
{
}

long long ProgressRoom::nextReport() const {
  return _cycles * (_reports + 1) / REPORTS;
}

void ProgressRoom::report() {
  _reports++;
  _out << std::setw(3) << _reports * PERCENT / REPORTS << "%" << std::endl;
}

void ProgressRoom::runFor(long long cycles) {
  const long long end = _ran + cycles;
  while (_ran < end) {
    const long long stop = std::min(end, nextReport());
    _room->runFor(stop - _ran);
    _ran = stop;
    if (_ran == nextReport()) {
      report();
    }
  }
}

void ProgressRoom::type(int station, const std::string& text) {
  _room->type(station, text);
}

void ProgressRoom::savePack(int station, const std::string& path) {
  _room->savePack(station, path);
}

void ProgressRoom::saveSnapshot(const std::string& path) {
  _room->saveSnapshot(path);
}

void ProgressRoom::savePicture(int station, const std::string& path) {
  _room->savePicture(station, path);
}

bool ProgressRoom::shows(int station, const std::string& text) {
  return _room->shows(station, text);
}

bool ProgressRoom::isInSwat(int station) {
  return _room->isInSwat(station);
}

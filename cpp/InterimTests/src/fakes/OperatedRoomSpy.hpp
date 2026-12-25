#ifndef OperatedRoomSpy_hpp
#define OperatedRoomSpy_hpp

#include "running/OperatedRoom.hpp"

#include <limits>
#include <string>
#include <vector>


class OperatedRoomSpy : public OperatedRoom {
private:
  std::vector<std::string> _steps;
  long long                _ran         = 0;
  std::string              _shown;
  long long                _shownAfter  = std::numeric_limits<long long>::max();
  long long                _shownUntil  = 0;
  long long                _inSwatAfter = std::numeric_limits<long long>::max();

public:
  void fallIntoSwatAfter(long long cycles) {
    _inSwatAfter = cycles;
  }

  void showAfter(long long cycles, const std::string& text) {
    _shown      = text;
    _shownAfter = cycles;
  }

  void runFor(long long cycles) override {
    _ran += cycles;
    _steps.push_back("ran " + std::to_string(cycles));
  }

  void type(int station, const std::string& text) override {
    _steps.push_back("typed " + text + " at " + std::to_string(station));
  }

  void savePack(int station, const std::string& path) override {
    _steps.push_back("saved " + path + " of " + std::to_string(station));
  }

  void saveSnapshot(const std::string& path) override {
    _steps.push_back("snapshot in " + path);
  }

  void savePicture(int station, const std::string& path) override {
    _steps.push_back("picture " + path + " of " + std::to_string(station));
  }

  void showUntil(long long cycles, const std::string& text) {
    _shown      = text;
    _shownUntil = cycles;
  }

  bool shows(int, const std::string& text) override {
    return text == _shown && (_ran >= _shownAfter || _ran < _shownUntil);
  }

  bool isInSwat(int) override {
    return _ran >= _inSwatAfter;
  }

  long long ran() const {
    return _ran;
  }

  const std::vector<std::string>& steps() const {
    return _steps;
  }

};


#endif

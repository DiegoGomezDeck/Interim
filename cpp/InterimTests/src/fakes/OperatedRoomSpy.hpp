#ifndef OperatedRoomSpy_hpp
#define OperatedRoomSpy_hpp

#include "running/OperatedRoom.hpp"

#include <string>
#include <vector>


class OperatedRoomSpy : public OperatedRoom {
private:
  std::vector<std::string> _steps;

public:
  void runFor(long long cycles) override {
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

  const std::vector<std::string>& steps() const {
    return _steps;
  }

};


#endif

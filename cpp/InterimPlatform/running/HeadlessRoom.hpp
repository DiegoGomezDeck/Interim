#ifndef HeadlessRoom_hpp
#define HeadlessRoom_hpp

#include "Room.hpp"
#include "room/CycledMachine.hpp"
#include "room/RoomSessions.hpp"
#include "running/HeadlessLane.hpp"
#include "running/HeadlessStation.hpp"
#include "running/OperatedRoom.hpp"
#include "running/RunSessions.hpp"
#include "snapshots/RoomFile.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <memory>
#include <ostream>
#include <string>
#include <vector>


class HeadlessRoom : public OperatedRoom {
private:
  const RoomFile                                      _file;
  const std::string                                   _restricted;
  const std::vector<std::unique_ptr<HeadlessStation>> _stations;
  const RunSessions                                   _runSessions;
  const RoomSessions                                  _sessions;
  const std::vector<std::unique_ptr<HeadlessLane>>    _lanes;

  static std::vector<std::unique_ptr<HeadlessStation>> stationsOf(const Room& room, const std::string& resources, const std::string& restricted, std::ostream& out);

  static std::vector<std::unique_ptr<HeadlessStation>> stationsOf(const Room& room, const RoomSnapshot& snapshot, const std::string& resources, const std::string& restricted, std::ostream& out);

  static std::vector<std::unique_ptr<HeadlessLane>> lanesOf(const Room& room, const std::vector<CycledMachine*>& machines);

  static RunSessions runSessionsOf(const std::vector<std::unique_ptr<HeadlessStation>>& stations);

  HeadlessStation& station(int index) const;

public:
  HeadlessRoom(const RoomFile& file, const std::string& resources, const std::string& restricted, std::ostream& out);

  HeadlessRoom(const RoomFile& today, const RoomSnapshot& snapshot, const std::string& resources, const std::string& restricted, std::ostream& out);

  HeadlessRoom(const HeadlessRoom&) = delete;

  HeadlessRoom& operator=(const HeadlessRoom&) = delete;

  void runFor(long long cycles) override;

  void type(int station, const std::string& text) override;

  void savePack(int station, const std::string& path) override;

  void saveSnapshot(const std::string& path) override;

  void savePicture(int station, const std::string& path) override;

  bool shows(int station, const std::string& text) override;

  bool isInSwat(int station) override;

  RoomSnapshot snapshot();

};


#endif

#ifndef CabledRoomRun_hpp
#define CabledRoomRun_hpp

#include "Room.hpp"
#include "acceptance/CabledStation.hpp"
#include "fakes/MillisClockFake.hpp"
#include "room/CableLane.hpp"

#include <memory>
#include <vector>


class CabledRoomRun {
private:
  static constexpr double FRAME_MILLIS = 20;

  const std::vector<std::unique_ptr<CabledStation>> _stations;
  MillisClockFake                                   _clock;
  CableLane                                         _lane;

  static std::vector<std::unique_ptr<CabledStation>> stationsOf(const Room& room);

  static std::vector<CycledMachine*> machinesOf(const std::vector<std::unique_ptr<CabledStation>>& stations);

public:
  explicit CabledRoomRun(const Room& room);

  CabledRoomRun(const CabledRoomRun&) = delete;

  CabledRoomRun& operator=(const CabledRoomRun&) = delete;

  CabledStation& station(int index);

  void runUntil(long long cycle);

  void runFor(long long cycles);

};


#endif

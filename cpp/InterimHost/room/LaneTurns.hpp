#ifndef LaneTurns_hpp
#define LaneTurns_hpp

#include "RoomLane.hpp"
#include "room/CableLane.hpp"
#include "room/CycledMachine.hpp"
#include "room/MachineTurns.hpp"
#include "room/RoomClock.hpp"
#include "room/SteppedMachine.hpp"
#include "session/MillisClock.hpp"

#include <memory>
#include <vector>


class LaneTurns {
private:
  const RoomClock* const           _clock;
  const std::unique_ptr<CableLane> _cableLane;
  MachineTurns                     _turns;

  static std::unique_ptr<CableLane> cableLaneOf(const RoomLane& lane, const std::vector<CycledMachine*>& cycled, MillisClock* clock);

  static std::vector<SteppedMachine*> turnTakersOf(CableLane* cableLane, const std::vector<SteppedMachine*>& stepped);

public:
  LaneTurns(const RoomLane& lane, const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock);

  LaneTurns(const LaneTurns&) = delete;

  LaneTurns& operator=(const LaneTurns&) = delete;

  void step();

  void awaitSilence();

};


#endif

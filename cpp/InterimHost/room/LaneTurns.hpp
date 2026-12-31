#ifndef LaneTurns_hpp
#define LaneTurns_hpp

#include "RoomLane.hpp"
#include "ethernet/EthernetTurns.hpp"
#include "room/CableLane.hpp"
#include "room/CycledMachine.hpp"
#include "room/MachineTurns.hpp"
#include "room/RoomClock.hpp"
#include "room/SteppedMachine.hpp"
#include "session/MillisClock.hpp"

#include <vector>


class LaneTurns {
private:
  const RoomClock* const _clock;
  CableLane* const       _cableLane;
  MachineTurns           _turns;

  static CableLane* cableLaneOf(const RoomLane& lane, const std::vector<CycledMachine*>& cycled, MillisClock* clock);

  static std::vector<SteppedMachine*> turnTakersOf(CableLane* cableLane, const std::vector<SteppedMachine*>& stepped);

public:
  LaneTurns(const RoomLane& lane, const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock);

  LaneTurns(const LaneTurns&) = delete;

  LaneTurns& operator=(const LaneTurns&) = delete;

  ~LaneTurns();

  void giveTurnsWith(EthernetTurns* turns);

  void step();

  void awaitSilence();

};


#endif

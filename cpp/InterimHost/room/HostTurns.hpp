#ifndef HostTurns_hpp
#define HostTurns_hpp

#include "RoomLane.hpp"
#include "room/CycledMachine.hpp"
#include "room/LaneTurns.hpp"
#include "room/NoRoomLock.hpp"
#include "room/RoomClock.hpp"
#include "room/RoomLock.hpp"
#include "room/RoomRunner.hpp"
#include "room/SteppedMachine.hpp"

#include <vector>


class HostTurns : public RoomRunner {
private:
  const std::vector<RoomLane> _lanes;
  NoRoomLock                  _lock;
  std::vector<LaneTurns*>     _turns;

public:
  explicit HostTurns(const std::vector<RoomLane>& lanes);

  HostTurns(const HostTurns&) = delete;

  HostTurns& operator=(const HostTurns&) = delete;

  ~HostTurns() override;

  RoomLock* lock() override;

  void start(const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock) override;

  void frame() override;

  void awaitSilence() override;

  void stop() override;

};


#endif

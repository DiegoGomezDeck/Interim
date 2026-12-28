#ifndef LaneThreads_hpp
#define LaneThreads_hpp

#include "RoomLane.hpp"
#include "room/CycledMachine.hpp"
#include "room/FrameTimers.hpp"
#include "room/LaneLocks.hpp"
#include "room/LaneThread.hpp"
#include "room/RoomClock.hpp"
#include "room/RoomLock.hpp"
#include "room/RoomRunner.hpp"
#include "room/SteppedMachine.hpp"

#include <memory>
#include <vector>


class LaneThreads : public RoomRunner {
private:
  const std::vector<RoomLane>              _lanes;
  FrameTimers* const                       _timers;
  LaneLocks                                _locks;
  std::vector<std::unique_ptr<LaneThread>> _threads;

public:
  LaneThreads(const std::vector<RoomLane>& lanes, FrameTimers* timers);

  RoomLock* lock() override;

  void start(const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock) override;

  void frame() override;

  void awaitSilence() override;

  void stop() override;

};


#endif

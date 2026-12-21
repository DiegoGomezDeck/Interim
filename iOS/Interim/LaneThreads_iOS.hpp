#ifndef LaneThreads_iOS_hpp
#define LaneThreads_iOS_hpp

#include "LaneThread_iOS.hpp"
#include "RoomLane.hpp"
#include "RoomRunner_iOS.hpp"
#include "room/LaneLocks.hpp"

#include <memory>
#include <vector>


class LaneThreads_iOS : public RoomRunner_iOS {
private:
  const std::vector<RoomLane>                  _lanes;
  LaneLocks                                    _locks;
  const int                                    _framesPerSecond;
  std::vector<std::unique_ptr<LaneThread_iOS>> _threads;

  static std::vector<SteppedMachine*> machinesOf(const RoomLane& lane, const std::vector<SteppedMachine*>& machines);

public:
  LaneThreads_iOS(const std::vector<RoomLane>& lanes, int framesPerSecond);

  RoomLock* lock() override;

  void start(const std::vector<SteppedMachine*>& machines) override;

  void frame() override;

  void stop() override;

};


#endif

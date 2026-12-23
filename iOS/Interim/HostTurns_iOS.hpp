#ifndef HostTurns_iOS_hpp
#define HostTurns_iOS_hpp

#include "RoomLane.hpp"
#include "RoomRunner_iOS.hpp"
#include "room/LaneTurns.hpp"
#include "room/NoRoomLock.hpp"

#include <memory>
#include <vector>


class HostTurns_iOS : public RoomRunner_iOS {
private:
  const std::vector<RoomLane>             _lanes;
  NoRoomLock                              _lock;
  std::vector<std::unique_ptr<LaneTurns>> _turns;

public:
  explicit HostTurns_iOS(const std::vector<RoomLane>& lanes);

  RoomLock* lock() override;

  void start(const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, MillisClock* clock) override;

  void frame() override;

  void awaitSilence() override;

  void stop() override;

};


#endif

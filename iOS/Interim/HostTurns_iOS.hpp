#ifndef HostTurns_iOS_hpp
#define HostTurns_iOS_hpp

#include "RoomRunner_iOS.hpp"
#include "room/MachineTurns.hpp"
#include "room/NoRoomLock.hpp"

#include <memory>
#include <vector>


class HostTurns_iOS : public RoomRunner_iOS {
private:
  NoRoomLock                    _lock;
  std::unique_ptr<MachineTurns> _turns;

public:
  HostTurns_iOS();

  RoomLock* lock() override;

  void start(const std::vector<SteppedMachine*>& machines) override;

  void frame() override;

  void stop() override;

};


#endif

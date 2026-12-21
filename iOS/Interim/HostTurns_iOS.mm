#import "HostTurns_iOS.hpp"


HostTurns_iOS::HostTurns_iOS() :
  _lock(),
  _turns()
{
}

RoomLock* HostTurns_iOS::lock() {
  return &_lock;
}

void HostTurns_iOS::start(const std::vector<SteppedMachine*>& machines) {
  _turns = std::make_unique<MachineTurns>(machines);
}

void HostTurns_iOS::frame() {
  _turns->step();
}

void HostTurns_iOS::stop() {
}

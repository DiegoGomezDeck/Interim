#ifndef RoomLockObserverSpy_hpp
#define RoomLockObserverSpy_hpp

#include "room/RoomLockObserver.hpp"

#include <vector>


class RoomLockObserverSpy : public RoomLockObserver {
private:
  std::vector<double> _waits;

public:
  const std::vector<double>& waits() const {
    return _waits;
  }

  void hostWaited(double millis) override {
    _waits.push_back(millis);
  }

};


#endif

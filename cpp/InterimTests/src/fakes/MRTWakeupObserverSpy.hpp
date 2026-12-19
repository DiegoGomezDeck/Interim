#ifndef MRTWakeupObserverSpy_hpp
#define MRTWakeupObserverSpy_hpp

#include "display/MRTWakeupObserver.hpp"


class MRTWakeupObserverSpy : public MRTWakeupObserver {
private:
  int _wakeups;

public:
  MRTWakeupObserverSpy() :
  _wakeups(0)
  {
  }

  int wakeups() const {
    return _wakeups;
  }

  void mrtWakeup() override {
    _wakeups++;
  }
};


#endif

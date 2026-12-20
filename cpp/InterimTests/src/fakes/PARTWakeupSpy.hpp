#ifndef PARTWakeupSpy_hpp
#define PARTWakeupSpy_hpp

#include "memory/PARTWakeup.hpp"


class PARTWakeupSpy : public PARTWakeup {
private:
  int _wakeups;

public:
  PARTWakeupSpy() :
  _wakeups(0)
  {
  }

  int wakeups() const {
    return _wakeups;
  }

  void wakePART() override {
    _wakeups++;
  }
};


#endif

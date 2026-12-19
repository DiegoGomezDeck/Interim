#ifndef ClockStopObserverSpy_hpp
#define ClockStopObserverSpy_hpp

#include "cpu/ClockStopObserver.hpp"
#include "microcode/Task.hpp"


class ClockStopObserverSpy : public ClockStopObserver {
private:
  int  _coincidences;
  Task _task;
  int  _address;

public:
  ClockStopObserverSpy() :
  _coincidences(0),
  _task(Task::EMULATOR),
  _address(-1)
  {
  }

  int coincidences() const {
    return _coincidences;
  }

  Task task() const {
    return _task;
  }

  int address() const {
    return _address;
  }

  void clockStopCoincidesWithMemoryWait(Task task, int address) override {
    _coincidences++;
    _task    = task;
    _address = address;
  }
};


#endif

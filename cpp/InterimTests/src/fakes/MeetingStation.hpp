#ifndef MeetingStation_hpp
#define MeetingStation_hpp

#include "ethernet/EthernetStation.hpp"
#include "ethernet/EthernetTransceiver.hpp"

#include <atomic>
#include <set>
#include <thread>


class MeetingStation : public EthernetStation {
private:
  std::atomic<int>* const   _present;
  const int                 _expected;
  std::set<std::thread::id> _threads;
  int                       _cycles;

public:
  MeetingStation(std::atomic<int>* present, int expected) :
    _present(present),
    _expected(expected),
    _threads(),
    _cycles(0)
  {
  }

  void plugInto(EthernetTransceiver*) override {
  }

  void cycle() override {
    if (_cycles == 0) {
      (*_present)++;
      while (*_present < _expected) {
        std::this_thread::yield();
      }
    }
    _threads.insert(std::this_thread::get_id());
    _cycles++;
  }

  bool isHalted() const override {
    return false;
  }

  long long cycles() const override {
    return _cycles;
  }

  const std::set<std::thread::id>& threads() const {
    return _threads;
  }

};


#endif

#ifndef HeadlessLane_hpp
#define HeadlessLane_hpp

#include "room/CableLane.hpp"
#include "room/CycledMachine.hpp"
#include "running/FrameClock.hpp"

#include <vector>


class HeadlessLane {
private:
  FrameClock _clock;
  CableLane  _lane;

public:
  explicit HeadlessLane(const std::vector<CycledMachine*>& machines);

  HeadlessLane(const HeadlessLane&) = delete;

  HeadlessLane& operator=(const HeadlessLane&) = delete;

  void runFor(long long cycles);

  void awaitSilence();

};


#endif

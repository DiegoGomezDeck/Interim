#ifndef HeadlessLane_hpp
#define HeadlessLane_hpp

#include "room/AltoThreads.hpp"
#include "room/CableLane.hpp"
#include "room/CycledMachine.hpp"
#include "running/FrameClock.hpp"

#include <vector>


class HeadlessLane {
private:
  AltoThreads _altoThreads;
  FrameClock  _clock;
  CableLane   _lane;

  static void keepPriority();

public:
  explicit HeadlessLane(const std::vector<CycledMachine*>& machines);

  HeadlessLane(const HeadlessLane&) = delete;

  HeadlessLane& operator=(const HeadlessLane&) = delete;

  void runFor(long long cycles);

  void awaitSilence();

};


#endif

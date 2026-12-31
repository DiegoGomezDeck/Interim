#ifndef CableLane_hpp
#define CableLane_hpp

#include "ethernet/EthernetStations.hpp"
#include "ethernet/EthernetTurns.hpp"
#include "room/CycledMachine.hpp"
#include "room/SteppedMachine.hpp"
#include "session/MillisClock.hpp"
#include "session/RealTimePacer.hpp"
#include "timing/AltoTiming.hpp"

#include <vector>


class CableLane : public SteppedMachine {
public:
  static constexpr long long LONGEST_WAIT_CYCLES = AltoTiming::CYCLES_PER_SECOND;

private:
  static const int ONE_CYCLE = 1;

  const std::vector<CycledMachine*> _machines;
  MillisClock* const                _clock;
  EthernetStations                  _stations;
  RealTimePacer                     _pacer;

  std::vector<CycledMachine*> runningMachines() const;

public:
  CableLane(const std::vector<CycledMachine*>& machines, MillisClock* clock);

  CableLane(const CableLane&) = delete;

  CableLane& operator=(const CableLane&) = delete;

  void giveTurnsWith(EthernetTurns* turns);

  void step() override;

  bool isHalted() const override;

  long long cycles() const;

  void awaitSilence();

};


#endif

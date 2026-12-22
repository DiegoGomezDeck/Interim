#ifndef CableLane_hpp
#define CableLane_hpp

#include "ethernet/EthernetStations.hpp"
#include "room/CycledMachine.hpp"
#include "room/SteppedMachine.hpp"
#include "session/MillisClock.hpp"
#include "session/RealTimePacer.hpp"

#include <vector>


class CableLane : public SteppedMachine {
private:
  const std::vector<CycledMachine*> _machines;
  MillisClock* const                _clock;
  EthernetStations                  _stations;
  RealTimePacer                     _pacer;

  std::vector<CycledMachine*> runningMachines() const;

public:
  CableLane(const std::vector<CycledMachine*>& machines, MillisClock* clock);

  CableLane(const CableLane&) = delete;

  CableLane& operator=(const CableLane&) = delete;

  void step() override;

  bool isHalted() const override;

  long long cycles() const;

};


#endif

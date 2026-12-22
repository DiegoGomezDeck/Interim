#ifndef CableLane_hpp
#define CableLane_hpp

#include "ethernet/EthernetHub.hpp"
#include "ethernet/EthernetHubPort.hpp"
#include "room/CycledMachine.hpp"
#include "room/SteppedMachine.hpp"
#include "session/MillisClock.hpp"
#include "session/RealTimePacer.hpp"

#include <memory>
#include <vector>


class CableLane : public SteppedMachine {
private:
  const std::vector<CycledMachine*>                   _machines;
  MillisClock* const                                  _clock;
  EthernetHub                                         _hub;
  const std::vector<std::unique_ptr<EthernetHubPort>> _ports;
  RealTimePacer                                       _pacer;

  static std::vector<std::unique_ptr<EthernetHubPort>> portsOn(EthernetHub* hub, size_t count);

  void plugInMachines();

  std::vector<CycledMachine*> runningMachines() const;

  void runInTurns(const std::vector<CycledMachine*>& running, int cycles);

public:
  CableLane(const std::vector<CycledMachine*>& machines, MillisClock* clock);

  CableLane(const CableLane&) = delete;

  CableLane& operator=(const CableLane&) = delete;

  void step() override;

  bool isHalted() const override;

  long long cycles() const;

};


#endif

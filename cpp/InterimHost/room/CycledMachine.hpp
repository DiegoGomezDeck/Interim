#ifndef CycledMachine_hpp
#define CycledMachine_hpp

#include "ethernet/EthernetTransceiver.hpp"


class CycledMachine {
public:
  virtual ~CycledMachine() {
  }

  virtual void plugInto(EthernetTransceiver* transceiver) = 0;

  virtual void startFrame(double startMillis) = 0;

  virtual void cycle() = 0;

  virtual void endFrame() = 0;

  virtual bool isHalted() const = 0;

};


#endif

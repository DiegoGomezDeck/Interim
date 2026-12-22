#ifndef CycledMachine_hpp
#define CycledMachine_hpp

#include "ethernet/EthernetStation.hpp"


class CycledMachine : public EthernetStation {
public:
  virtual void startFrame(double startMillis) = 0;

  virtual void endFrame() = 0;

};


#endif

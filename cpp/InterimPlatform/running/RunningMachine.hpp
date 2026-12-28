#ifndef RunningMachine_hpp
#define RunningMachine_hpp

#include "running/RunSession.hpp"


class RunningMachine {
public:
  virtual ~RunningMachine() {
  }

  virtual RunSession* runSession() = 0;

  virtual void showPower() = 0;

};


#endif

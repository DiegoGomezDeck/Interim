#ifndef RunningMachine_hpp
#define RunningMachine_hpp

#include "session/InterimSession.hpp"


class RunningMachine {
public:
  virtual ~RunningMachine() {
  }

  virtual InterimSession* session() = 0;

  virtual void showPower(bool on) = 0;

};


#endif

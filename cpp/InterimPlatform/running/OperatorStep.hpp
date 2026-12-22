#ifndef OperatorStep_hpp
#define OperatorStep_hpp

#include "running/OperatedRoom.hpp"


class OperatorStep {
public:
  virtual ~OperatorStep() {
  }

  virtual long long cycles() const = 0;

  virtual void performOn(OperatedRoom* room) const = 0;

};


#endif

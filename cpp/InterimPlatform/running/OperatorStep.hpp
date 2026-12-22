#ifndef OperatorStep_hpp
#define OperatorStep_hpp

#include "running/OperatedRoom.hpp"


class OperatorStep {
public:
  virtual ~OperatorStep() {
  }

  virtual void performOn(OperatedRoom* room) const = 0;

};


#endif

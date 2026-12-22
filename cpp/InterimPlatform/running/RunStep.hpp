#ifndef RunStep_hpp
#define RunStep_hpp

#include "running/OperatorStep.hpp"


class RunStep : public OperatorStep {
private:
  const long long _cycles;

public:
  explicit RunStep(long long cycles);

  void performOn(OperatedRoom* room) const override;

};


#endif

#ifndef RefusingFunctionsFake_hpp
#define RefusingFunctionsFake_hpp

#include "fakes/TaskSpecificFunctionsSpy.hpp"


class RefusingFunctionsFake : public TaskSpecificFunctionsSpy {
public:
  RefusingFunctionsFake() :
  TaskSpecificFunctionsSpy(0)
  {
  }

  bool isEmulated(const MicroInstruction& instruction) const override {
    return !instruction.hasTaskSpecificBS() && !instruction.hasTaskSpecificF1() && instruction.f1() != SpecialFunction1::BLOCK && !instruction.hasTaskSpecificF2();
  }
};


#endif

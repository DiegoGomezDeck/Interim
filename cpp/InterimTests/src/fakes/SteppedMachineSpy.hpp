#ifndef SteppedMachineSpy_hpp
#define SteppedMachineSpy_hpp

#include "room/SteppedMachine.hpp"

#include <string>
#include <vector>


class SteppedMachineSpy : public SteppedMachine {
private:
  const std::string         _name;
  std::vector<std::string>* _steps;
  int                       _stepsBeforeHalting;

public:
  SteppedMachineSpy(const std::string& name, std::vector<std::string>* steps, int stepsBeforeHalting) :
    _name(name),
    _steps(steps),
    _stepsBeforeHalting(stepsBeforeHalting)
  {
  }

  void step() override {
    _steps->push_back(_name);
    _stepsBeforeHalting--;
  }

  void runAgain() {
    _stepsBeforeHalting = 1;
  }

  bool isHalted() const override {
    return _stepsBeforeHalting <= 0;
  }

};


#endif

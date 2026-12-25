#ifndef AwaitStep_hpp
#define AwaitStep_hpp

#include "running/OperatorStep.hpp"

#include <string>


class AwaitStep : public OperatorStep {
private:
  const int         _station;
  const long long   _cycles;
  const std::string _text;

  std::string alto() const;

  std::string complaint() const;

public:
  AwaitStep(int station, long long cycles, const std::string& text);

  long long cycles() const override;

  void performOn(OperatedRoom* room) const override;

};


#endif

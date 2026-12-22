#ifndef TypeStep_hpp
#define TypeStep_hpp

#include "running/OperatorStep.hpp"

#include <string>


class TypeStep : public OperatorStep {
private:
  const int         _station;
  const std::string _text;

public:
  TypeStep(int station, const std::string& text);

  long long cycles() const override;

  void performOn(OperatedRoom* room) const override;

};


#endif

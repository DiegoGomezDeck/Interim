#ifndef SaveStep_hpp
#define SaveStep_hpp

#include "running/OperatorStep.hpp"

#include <string>


class SaveStep : public OperatorStep {
private:
  const int         _station;
  const std::string _path;

public:
  SaveStep(int station, const std::string& path);

  long long cycles() const override;

  void performOn(OperatedRoom* room) const override;

};


#endif

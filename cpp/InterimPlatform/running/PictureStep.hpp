#ifndef PictureStep_hpp
#define PictureStep_hpp

#include "running/OperatorStep.hpp"

#include <string>


class PictureStep : public OperatorStep {
private:
  const int         _station;
  const std::string _path;

public:
  PictureStep(int station, const std::string& path);

  long long cycles() const override;

  void performOn(OperatedRoom* room) const override;

};


#endif

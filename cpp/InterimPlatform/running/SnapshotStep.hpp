#ifndef SnapshotStep_hpp
#define SnapshotStep_hpp

#include "running/OperatorStep.hpp"

#include <string>


class SnapshotStep : public OperatorStep {
private:
  const std::string _path;

public:
  explicit SnapshotStep(const std::string& path);

  long long cycles() const override;

  void performOn(OperatedRoom* room) const override;

};


#endif

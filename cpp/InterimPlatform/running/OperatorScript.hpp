#ifndef OperatorScript_hpp
#define OperatorScript_hpp

#include "running/OperatedRoom.hpp"
#include "running/OperatorStep.hpp"

#include <memory>
#include <string>
#include <vector>


class OperatorScript {
private:
  std::vector<std::unique_ptr<OperatorStep>> _steps;

  static std::unique_ptr<OperatorStep> stepOf(const std::string& line);

  static std::string typedText(const std::string& text);

public:
  explicit OperatorScript(const std::string& text);

  long long cycles() const;

  void performOn(OperatedRoom* room) const;

};


#endif

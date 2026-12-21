#ifndef PlannedMachine_hpp
#define PlannedMachine_hpp

#include <string>


class PlannedMachine {
private:
  std::string _run;
  std::string _label;

public:
  PlannedMachine(const std::string& run, const std::string& label);

  const std::string& run() const;

  const std::string& label() const;

};


#endif

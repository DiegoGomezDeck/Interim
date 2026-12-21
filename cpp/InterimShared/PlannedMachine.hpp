#ifndef PlannedMachine_hpp
#define PlannedMachine_hpp

#include "Run.hpp"

#include <string>


class PlannedMachine {
private:
  static const int NO_HOST_ADDRESS = 0;

  std::string _run;
  std::string _label;
  bool        _hasHostAddress;
  int         _hostAddress;

public:
  PlannedMachine(const std::string& run, const std::string& label);

  PlannedMachine(const std::string& run, const std::string& label, int hostAddress);

  const std::string& run() const;

  const std::string& label() const;

  bool hasHostAddress() const;

  int hostAddress() const;

  Run runAsPlanned(const Run& run) const;

};


#endif

#ifndef PlannedMachine_hpp
#define PlannedMachine_hpp

#include "Run.hpp"
#include "RunCommand.hpp"

#include <string>
#include <vector>


class PlannedMachine {
private:
  static const int NO_HOST_ADDRESS = 0;

  std::string             _run;
  std::string             _label;
  bool                    _hasHostAddress;
  int                     _hostAddress;
  bool                    _givesHelp;
  std::string             _help;
  bool                    _givesCommands;
  std::vector<RunCommand> _commands;

  PlannedMachine(const PlannedMachine& planned, bool givesHelp, const std::string& help, bool givesCommands, const std::vector<RunCommand>& commands);

public:
  PlannedMachine(const std::string& run, const std::string& label);

  PlannedMachine(const std::string& run, const std::string& label, int hostAddress);

  explicit PlannedMachine(const PlannedMachine& other);

  PlannedMachine withHelp(const std::string& help) const;

  PlannedMachine withCommands(const std::vector<RunCommand>& commands) const;

  const std::string& run() const;

  const std::string& label() const;

  bool hasHostAddress() const;

  int hostAddress() const;

  bool givesHelp() const;

  const std::string& help() const;

  bool givesCommands() const;

  const std::vector<RunCommand>& commands() const;

  Run runAsPlanned(const Run& run) const;

};


#endif

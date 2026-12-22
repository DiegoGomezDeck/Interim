#include "PlannedMachine.hpp"


PlannedMachine::PlannedMachine(const std::string& run, const std::string& label) :
  _run(run),
  _label(label),
  _hasHostAddress(false),
  _hostAddress(NO_HOST_ADDRESS),
  _givesHelp(false),
  _help(),
  _givesCommands(false),
  _commands()
{
}

PlannedMachine::PlannedMachine(const std::string& run, const std::string& label, int hostAddress) :
  _run(run),
  _label(label),
  _hasHostAddress(true),
  _hostAddress(hostAddress),
  _givesHelp(false),
  _help(),
  _givesCommands(false),
  _commands()
{
}

PlannedMachine::PlannedMachine(const PlannedMachine& other) :
  _run(other._run),
  _label(other._label),
  _hasHostAddress(other._hasHostAddress),
  _hostAddress(other._hostAddress),
  _givesHelp(other._givesHelp),
  _help(other._help),
  _givesCommands(other._givesCommands),
  _commands(other._commands)
{
}

PlannedMachine::PlannedMachine(const PlannedMachine& planned, bool givesHelp, const std::string& help, bool givesCommands, const std::vector<RunCommand>& commands) :
  _run(planned._run),
  _label(planned._label),
  _hasHostAddress(planned._hasHostAddress),
  _hostAddress(planned._hostAddress),
  _givesHelp(givesHelp),
  _help(help),
  _givesCommands(givesCommands),
  _commands(commands)
{
}

PlannedMachine PlannedMachine::withHelp(const std::string& help) const {
  return PlannedMachine(*this, true, help, _givesCommands, _commands);
}

PlannedMachine PlannedMachine::withCommands(const std::vector<RunCommand>& commands) const {
  return PlannedMachine(*this, _givesHelp, _help, true, commands);
}

const std::string& PlannedMachine::run() const {
  return _run;
}

const std::string& PlannedMachine::label() const {
  return _label;
}

bool PlannedMachine::hasHostAddress() const {
  return _hasHostAddress;
}

int PlannedMachine::hostAddress() const {
  return _hostAddress;
}

bool PlannedMachine::givesHelp() const {
  return _givesHelp;
}

const std::string& PlannedMachine::help() const {
  return _help;
}

bool PlannedMachine::givesCommands() const {
  return _givesCommands;
}

const std::vector<RunCommand>& PlannedMachine::commands() const {
  return _commands;
}

Run PlannedMachine::runAsPlanned(const Run& run) const {
  const int                      hostAddress = _hasHostAddress ? _hostAddress : run.hostAddress();
  const std::string&             help        = _givesHelp ? _help : run.help();
  const std::vector<RunCommand>& commands    = _givesCommands ? _commands : run.commands();
  return run.onHostAddress(hostAddress).withHelpAndCommands(help, commands);
}

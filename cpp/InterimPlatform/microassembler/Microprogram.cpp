#include "Microprogram.hpp"

#include "microassembler/MicroText.hpp"
#include "microassembler/MicrocodeError.hpp"
#include "microcode/Tasks.hpp"

#include <stdexcept>


static const std::map<std::string, Task> TASKS = {
  {"EMULATOR", Task::EMULATOR},
  {"KSEC",     Task::KSEC},
  {"ETHER",    Task::ETHER},
  {"MRT",      Task::MRT},
  {"DWT",      Task::DWT},
  {"CURT",     Task::CURT},
  {"DHT",      Task::DHT},
  {"DVT",      Task::DVT},
  {"PART",     Task::PART},
  {"KWD",      Task::KWD}
};

Microprogram::Microprogram() :
  _symbols(),
  _constants(),
  _steps(),
  _labels(),
  _tasks(),
  _task(Task::EMULATOR),
  _taskStarts(false)
{
}

void Microprogram::read(const SourceLine& line) {
  try {
    if (line.text()[0] == '.') {
      readDirective(line.text());
    } else {
      readInstruction(line.number(), line.text());
    }
  }
  catch (const std::logic_error& refusal) {
    throw MicrocodeError(line.number(), refusal.what());
  }
}

void Microprogram::readDirective(const std::string& text) {
  const std::vector<std::string> words      = MicroText::words(text);
  const std::string              name       = words.size() > 1 ? words[1] : "";
  const std::string              expression = words.size() > 2 ? text.substr(text.find(name) + name.size()) : "";
  if (words[0] == ".constant") {
    _symbols.defineConstant(name, expression);
  } else if (words[0] == ".register") {
    _symbols.defineRegister(name, expression);
  } else if (words[0] == ".task") {
    startTask(name);
  } else {
    throw std::invalid_argument("unknown directive " + words[0]);
  }
}

int Microprogram::taskNumber(const std::string& name) const {
  const std::map<std::string, Task>::const_iterator found = TASKS.find(name);
  return found == TASKS.end() ? _symbols.valueOf(name) : (int) found->second;
}

void Microprogram::startTask(const std::string& name) {
  const int number = taskNumber(name);
  if (number < 0 || number >= Tasks::COUNT) {
    throw std::invalid_argument("no task " + name);
  }
  _task       = (Task) number;
  _taskStarts = true;
  if (!_tasks.insert(_task).second) {
    throw std::invalid_argument("task " + name + " starts twice");
  }
}

void Microprogram::readInstruction(int line, const std::string& text) {
  if (_tasks.empty()) {
    throw std::invalid_argument("a microinstruction before any .task");
  }
  std::string clauses = text;
  for (size_t colon = clauses.find(':'); MicroText::isName(clauses.substr(0, colon)) && colon != std::string::npos; colon = clauses.find(':')) {
    define(clauses.substr(0, colon));
    clauses = MicroText::trimmed(clauses.substr(colon + 1));
  }
  if (!clauses.empty()) {
    _steps.push_back(MicroStep(line, _task, _taskStarts, MicroInstructionParser(clauses, _task, &_symbols, &_constants)));
    _taskStarts = false;
  }
}

void Microprogram::define(const std::string& label) {
  if (!_labels.insert({label, (int) _steps.size()}).second) {
    throw std::invalid_argument("two microinstructions are " + label);
  }
}

const std::vector<MicroStep>& Microprogram::steps() const {
  return _steps;
}

const ConstantLayout& Microprogram::constants() const {
  return _constants;
}

std::vector<int> Microprogram::successorsOf(int step) const {
  const MicroStep& named = _steps[(size_t) step];
  if (named.targets().empty()) {
    return {stepAfter(step)};
  }
  std::vector<int> successors;
  for (const std::string& target : named.targets()) {
    successors.push_back(successorNamed(target, named));
  }
  return successors;
}

int Microprogram::successorNamed(const std::string& target, const MicroStep& step) const {
  const std::map<std::string, int>::const_iterator found = _labels.find(target);
  if (found == _labels.end() || found->second == (int) _steps.size()) {
    throw MicrocodeError(step.line(), "no microinstruction is " + target);
  }
  return found->second;
}

int Microprogram::stepAfter(int step) const {
  const size_t next = (size_t) step + 1;
  if (next == _steps.size()) {
    throw MicrocodeError(_steps[(size_t) step].line(), "nothing comes after the last microinstruction");
  }
  if (_steps[next].startsTask()) {
    throw MicrocodeError(_steps[(size_t) step].line(), "it would run into another task");
  }
  return (int) next;
}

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
  const std::string clauses = withoutLabel(text);
  if (!clauses.empty()) {
    _steps.push_back(MicroStep(line, _task, _taskStarts, MicroInstructionParser(clauses, _task, &_symbols, &_constants)));
    _taskStarts = false;
  }
}

std::string Microprogram::withoutLabel(const std::string& text) {
  const size_t      colon = text.find(':');
  const std::string label = colon == std::string::npos ? "" : text.substr(0, colon);
  if (!MicroText::isName(label)) {
    return text;
  }
  if (!_labels.insert({label, (int) _steps.size()}).second) {
    throw std::invalid_argument("two microinstructions are " + label);
  }
  return MicroText::trimmed(text.substr(colon + 1));
}

const std::vector<MicroStep>& Microprogram::steps() const {
  return _steps;
}

const ConstantLayout& Microprogram::constants() const {
  return _constants;
}

std::vector<int> Microprogram::successorsOf(int step) const {
  std::vector<int> successors;
  for (const std::string& target : _steps[(size_t) step].targets()) {
    successors.push_back(_labels.at(target));
  }
  return successors;
}

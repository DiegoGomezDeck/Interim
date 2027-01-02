#include "MicroInstructionParser.hpp"

#include "cpu/MicroInstruction.hpp"
#include "microassembler/MicroFunctions.hpp"
#include "microassembler/MicroText.hpp"
#include "words/Word16.hpp"

#include <algorithm>
#include <map>
#include <stdexcept>


static const std::map<std::string, ALUFunction> ALU_FUNCTIONS = {
  {"",          ALUFunction::BUS},
  {"OR T",      ALUFunction::BUS_OR_T},
  {"AND T",     ALUFunction::BUS_AND_T},
  {"XOR T",     ALUFunction::BUS_XOR_T},
  {"+ 1",       ALUFunction::BUS_PLUS_1},
  {"- 1",       ALUFunction::BUS_MINUS_1},
  {"+ T",       ALUFunction::BUS_PLUS_T},
  {"- T",       ALUFunction::BUS_MINUS_T},
  {"- T - 1",   ALUFunction::BUS_MINUS_T_MINUS_1},
  {"+ T + 1",   ALUFunction::BUS_PLUS_T_PLUS_1},
  {"AND NOT T", ALUFunction::BUS_AND_NOT_T},
  {". T",       ALUFunction::BUS_DOT_T}
};

static const std::map<std::string, SpecialFunction1> SHIFTS = {
  {"L LSH 1", SpecialFunction1::L_LSH_1},
  {"L RSH 1", SpecialFunction1::L_RSH_1},
  {"L LCY 8", SpecialFunction1::L_LCY_8}
};

MicroInstructionParser::MicroInstructionParser(const std::string& clauses, Task task, const MicroSymbols* symbols, ConstantLayout* constants) :
  _symbols(symbols),
  _constants(constants),
  _task(task),
  _draft(),
  _targets(),
  _constant(),
  _branches(false)
{
  for (const std::string& clause : MicroText::split(clauses, ",")) {
    parseClause(clause);
  }
  if (!_constant.empty()) {
    _draft.readConstant(_constants->addressOf(_symbols->constant(_constant)));
  }
  refuseMemoryTwice();
}

const MicroInstructionDraft& MicroInstructionParser::draft() const {
  return _draft;
}

const std::vector<std::string>& MicroInstructionParser::targets() const {
  return _targets;
}

bool MicroInstructionParser::branches() const {
  return _branches;
}

void MicroInstructionParser::parseClause(const std::string& clause) {
  if (!clause.empty() && clause[0] == ':') {
    _targets = MicroText::split(clause.substr(1), "|");
    return;
  }
  std::vector<std::string> parts = MicroText::split(clause, "<-");
  const std::string        last  = parts.back();
  parts.pop_back();
  if (parts.empty()) {
    parseFunction(last);
  } else {
    parseLoad(parts, last);
  }
}

void MicroInstructionParser::parseFunction(const std::string& name) {
  MicroFunctions::perform(name, _task, &_draft);
  _branches = _branches || MicroFunctions::branches(name);
}

bool MicroInstructionParser::takesTheALU(const std::string& destination) {
  return destination == "L" || destination == "MAR";
}

void MicroInstructionParser::requireDestination(const std::string& name) const {
  if (!takesTheALU(name) && name != "T" && !MicroFunctions::isBusDestination(name, _task)) {
    throw std::invalid_argument("unknown destination " + name);
  }
}

void MicroInstructionParser::requireSRegisters() const {
  if (_task != Task::EMULATOR) {
    throw std::invalid_argument("only the emulator task has S registers and M");
  }
}

void MicroInstructionParser::parseLoad(const std::vector<std::string>& destinations, const std::string& source) {
  if (destinations.size() == 1 && _symbols->isRegister(destinations[0])) {
    loadRegister(destinations[0], source);
    return;
  }
  for (const std::string& destination : destinations) {
    requireDestination(destination);
  }
  const std::string operand = source.substr(0, source.find(' '));
  const ALUFunction aluf    = functionOf(source);
  if (aluf != ALUFunction::T) {
    drive(operand);
  }
  if (std::any_of(destinations.begin(), destinations.end(), takesTheALU) || std::count(destinations.begin(), destinations.end(), "T") != 0) {
    _draft.compute(aluf);
  }
  for (const std::string& destination : destinations) {
    loadDestination(destination, source, aluf);
  }
}

ALUFunction MicroInstructionParser::functionOf(const std::string& source) {
  if (source == "T") {
    return ALUFunction::T;
  }
  const size_t                                             space = source.find(' ');
  const std::string                                        rest  = space == std::string::npos ? "" : MicroText::trimmed(source.substr(space));
  const std::map<std::string, ALUFunction>::const_iterator found = ALU_FUNCTIONS.find(rest);
  if (found == ALU_FUNCTIONS.end()) {
    throw std::invalid_argument("the ALU has no function " + source);
  }
  return found->second;
}

void MicroInstructionParser::loadDestination(const std::string& destination, const std::string& source, ALUFunction aluf) {
  if (destination == "L") {
    _draft.loadL();
  } else if (destination == "MAR") {
    _draft.perform(SpecialFunction1::LOAD_MAR);
  } else if (destination == "T") {
    loadT(source, aluf);
  } else {
    MicroFunctions::loadFromBus(destination, _task, &_draft);
    loadFromBus(destination, aluf);
  }
}

void MicroInstructionParser::loadT(const std::string& source, ALUFunction aluf) {
  MicroInstructionDraft alone;
  alone.compute(aluf);
  if (!MicroInstruction(alone.word(0)).loadTFromALU()) {
    throw std::invalid_argument("T takes the bus, not the ALU's result, with " + source);
  }
  _draft.loadT();
}

void MicroInstructionParser::loadFromBus(const std::string& destination, ALUFunction aluf) {
  if (aluf != ALUFunction::BUS) {
    throw std::invalid_argument(destination + " takes the bus, not the ALU's result");
  }
  if (destination == "SETMODE") {
    setMode();
  }
}

void MicroInstructionParser::setMode() {
  if (_constant.empty()) {
    throw std::invalid_argument("SETMODE is only for a constant, as it branches on its bit 0");
  }
  _branches = _branches || Word16::isNegative(_symbols->constant(_constant));
}

void MicroInstructionParser::drive(const std::string& operand) {
  if (operand == "MD") {
    _draft.drive(BusSource::READ_MD);
  } else if (_symbols->isRegister(operand)) {
    driveRegister(_symbols->registerNumber(operand));
  } else {
    _symbols->constant(operand);
    _constant = operand;
  }
}

void MicroInstructionParser::driveRegister(int number) {
  const bool isS = number >= MicroSymbols::FIRST_S;
  if (isS) {
    requireSRegisters();
  }
  _draft.drive(isS ? BusSource::TASK_SPECIFIC_3 : BusSource::READ_R);
  _draft.selectR(isS ? number - MicroSymbols::FIRST_S : number);
}

void MicroInstructionParser::loadRegister(const std::string& name, const std::string& source) {
  const int number = _symbols->registerNumber(name);
  if (number >= MicroSymbols::FIRST_S) {
    loadS(number, source);
  } else {
    loadR(number, source);
  }
}

void MicroInstructionParser::loadR(int number, const std::string& source) {
  const std::map<std::string, SpecialFunction1>::const_iterator shift = SHIFTS.find(source);
  if (source != "L" && shift == SHIFTS.end()) {
    throw std::invalid_argument("an R register is loaded from L");
  }
  _draft.drive(BusSource::LOAD_R);
  _draft.selectR(number);
  if (shift != SHIFTS.end()) {
    _draft.perform(shift->second);
  }
}

void MicroInstructionParser::loadS(int number, const std::string& source) {
  if (source != "M") {
    throw std::invalid_argument("an S register is loaded from M");
  }
  requireSRegisters();
  _draft.drive(BusSource::TASK_SPECIFIC_4);
  _draft.selectR(number - MicroSymbols::FIRST_S);
}

void MicroInstructionParser::refuseMemoryTwice() const {
  if (_draft.performs(SpecialFunction1::LOAD_MAR) && _draft.performs(SpecialFunction2::LOAD_MD)) {
    throw std::invalid_argument("MAR<- and MD<- in one microinstruction refer to the extended memory");
  }
  if (_draft.performs(SpecialFunction1::LOAD_MAR) && _draft.readsMD()) {
    throw std::invalid_argument("MAR<- cannot take MD, which is of the previous reference");
  }
}

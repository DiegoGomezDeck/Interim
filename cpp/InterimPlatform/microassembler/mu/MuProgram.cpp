#include "MuProgram.hpp"

#include "microassembler/MicrocodeError.hpp"

#include <stdexcept>


static const char DECLARATION            = '$';
static const char PREDEFINITION          = '!';
static const char PREDEFINITION_BY_MASKS = '%';
static const int  WORD_BITS              = 16;
static const int  MICROINSTRUCTION_BITS  = 32;

static const std::map<MuSymbolType, int> MEMORIES = {
  {MuSymbolType::R_SOURCE, MicroBinary::REGISTERS},
  {MuSymbolType::CONSTANT, MicroBinary::CONSTANTS},
  {MuSymbolType::MASK_CONSTANT, MicroBinary::CONSTANTS}
};

static std::string labelOf(const std::string& text) {
  const size_t colon = text.find(':');
  return colon == std::string::npos || text.find_first_of(",_") < colon ? "" : text.substr(0, colon);
}

MuProgram::MuProgram() :
  _symbols(),
  _addresses(),
  _names(),
  _instructions()
{
}

void MuProgram::read(const MuStatement& statement) {
  try {
    readStatement(statement);
  }
  catch (const std::logic_error& refusal) {
    throw MicrocodeError(statement.place(), refusal.what());
  }
}

void MuProgram::readStatement(const MuStatement& statement) {
  switch (statement.text()[0]) {
    case DECLARATION:
      _symbols.define(statement.text());
      _names.add(MuSymbols::nameIn(statement.text()));
      break;
    case PREDEFINITION:
      _addresses.predefine(statement.text());
      _names.add(MuAddresses::namesInBlock(statement.text()));
      break;
    case PREDEFINITION_BY_MASKS:
      _addresses.predefineUnderMasks(statement.text());
      _names.add(MuAddresses::namesUnderMasks(statement.text()));
      break;
    default:
      readInstruction(statement);
      break;
  }
}

void MuProgram::readInstruction(const MuStatement& statement) {
  const std::string        label   = labelOf(statement.text());
  const std::string        clauses = label.empty() ? statement.text() : statement.text().substr(label.size() + 1);
  const MuMicroInstruction instruction(clauses, &_symbols);
  _names.add(label);
  _names.add(instruction.target());
  if (!instruction.target().empty()) {
    _addresses.mention(instruction.target());
  }
  _instructions.push_back({statement.place(), _addresses.place(label), instruction.draft(), instruction.target()});
}

int MuProgram::next(size_t instruction) const {
  const PlacedInstruction& placed = _instructions[instruction];
  if (!placed.target.empty()) {
    return addressOf(placed.target);
  }
  if (instruction + 1 == _instructions.size()) {
    throw std::invalid_argument("nothing comes after the last microinstruction");
  }
  return _instructions[instruction + 1].address;
}

int MuProgram::addressOf(const std::string& target) const {
  const MuSymbol* const symbol = _symbols.find(target);
  return symbol != nullptr && symbol->meaning().type() == MuSymbolType::ADDRESS ? symbol->meaning().value() : _addresses.addressOf(target);
}

std::map<int, MuFlowRules::Step> MuProgram::stepsByAddress() const {
  std::map<int, MuFlowRules::Step> steps;
  for (size_t instruction = 0; instruction < _instructions.size(); instruction++) {
    const PlacedInstruction& placed = _instructions[instruction];
    try {
      steps.insert({placed.address, {placed.place, placed.draft, next(instruction)}});
    }
    catch (const std::logic_error& refusal) {
      throw MicrocodeError(placed.place, refusal.what());
    }
  }
  return steps;
}

AssembledMicrocode MuProgram::assembled() const {
  std::vector<unsigned int> words((size_t) MuAddresses::COUNT, AssembledMicrocode::UNUSED_WORD);
  for (const std::pair<const int, MuFlowRules::Step>& step : stepsByAddress()) {
    words[(size_t) step.first] = step.second.draft.word(step.second.next);
  }
  return AssembledMicrocode(words, _symbols.constants().memory(), (int) _instructions.size(), _symbols.constants().count(), MuConstants::COUNT);
}

MicroBinary MuProgram::binary() const {
  MicroBinary binary;
  binary.defineMemory(MicroBinary::REGISTERS, WORD_BITS, "R");
  binary.defineMemory(MicroBinary::CONSTANTS, WORD_BITS, "CONSTANT");
  for (const std::pair<const int, unsigned short>& constant : _symbols.constants().places()) {
    binary.writeConstant(constant.first, constant.second);
  }
  binary.defineMemory(MicroBinary::MICROINSTRUCTIONS, MICROINSTRUCTION_BITS, "INSTRUCTION");
  for (const std::pair<const int, MuFlowRules::Step>& step : stepsByAddress()) {
    binary.writeMicroInstruction(step.first, step.second.draft.word(step.second.next));
  }
  for (const std::string& name : _names.inOrder()) {
    writeName(name, &binary);
  }
  return binary;
}

std::vector<std::string> MuProgram::warnings() const {
  const std::map<int, MuFlowRules::Step> steps = stepsByAddress();
  return MuFlowRules(steps).warnings();
}

void MuProgram::writeName(const std::string& name, MicroBinary* binary) const {
  const MuSymbol* const symbol = _symbols.find(name);
  if (symbol == nullptr || symbol->meaning().type() == MuSymbolType::ADDRESS) {
    binary->name(MicroBinary::MICROINSTRUCTIONS, addressOf(name), name);
    return;
  }
  const std::map<MuSymbolType, int>::const_iterator memory = MEMORIES.find(symbol->asSource().type());
  if (memory != MEMORIES.end()) {
    binary->name(memory->second, symbol->asSource().value(), name);
  }
}

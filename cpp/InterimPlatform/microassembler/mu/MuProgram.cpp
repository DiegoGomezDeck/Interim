#include "MuProgram.hpp"

#include "microassembler/MicrocodeError.hpp"

#include <stdexcept>


static const char DECLARATION            = '$';
static const char PREDEFINITION          = '!';
static const char PREDEFINITION_BY_MASKS = '%';

static std::string labelOf(const std::string& text) {
  const size_t colon = text.find(':');
  return colon == std::string::npos || text.find_first_of(",_") < colon ? "" : text.substr(0, colon);
}

MuProgram::MuProgram() :
  _symbols(),
  _addresses(),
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
      break;
    case PREDEFINITION:
      _addresses.predefine(statement.text());
      break;
    case PREDEFINITION_BY_MASKS:
      _addresses.predefineUnderMasks(statement.text());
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

AssembledMicrocode MuProgram::assembled() const {
  std::vector<unsigned int> words((size_t) MuAddresses::COUNT, AssembledMicrocode::UNUSED_WORD);
  for (size_t instruction = 0; instruction < _instructions.size(); instruction++) {
    const PlacedInstruction& placed = _instructions[instruction];
    try {
      words[(size_t) placed.address] = placed.draft.word(next(instruction));
    }
    catch (const std::logic_error& refusal) {
      throw MicrocodeError(placed.place, refusal.what());
    }
  }
  return AssembledMicrocode(words, _symbols.constants().memory(), (int) _instructions.size(), _symbols.constants().count(), MuConstants::COUNT);
}

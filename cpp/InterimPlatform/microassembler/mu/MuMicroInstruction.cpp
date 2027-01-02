#include "MuMicroInstruction.hpp"

#include "microassembler/MicroText.hpp"

#include <stdexcept>


static const int FIRST_S     = 040;
static const int BUS_SOURCES = 8;
static const int XMAR_F1     = (int) SpecialFunction1::LOAD_MAR;
static const int XMAR_F2     = (int) SpecialFunction2::LOAD_MD;
static const int MAGIC_F2    = (int) SpecialFunction2::TASK_SPECIFIC_11;

MuMicroInstruction::MuMicroInstruction(const std::string& clauses, const MuSymbols* symbols) :
  _symbols(symbols),
  _fields(),
  _target(),
  _loadsT(false),
  _loadsL(false),
  _readsConstant(false),
  _readsZero(false)
{
  for (const std::string& clause : MicroText::split(clauses, ",")) {
    if (!clause.empty()) {
      readClause(clause);
    }
  }
  readDeferredZero();
  refuseShiftsToS();
}

const std::string& MuMicroInstruction::target() const {
  return _target;
}

void MuMicroInstruction::readClause(const std::string& clause) {
  if (clause[0] == ':') {
    _target = clause.substr(1);
    return;
  }
  std::vector<std::string> parts = MicroText::split(clause, "_");
  if (parts.size() > 1) {
    const std::string source = parts.back();
    parts.pop_back();
    assign(parts, source);
    return;
  }
  const MuSymbol* const symbol = _symbols->find(clause);
  if (symbol == nullptr || !symbol->meaning().isClause()) {
    throw std::invalid_argument("unknown function " + clause);
  }
  apply(symbol->meaning());
}

void MuMicroInstruction::assign(const std::vector<std::string>& destinations, const std::string& source) {
  const int needs = loadDestinations(destinations);
  if (!readWhole(source, needs) && !readOperandAndFunction(source, needs)) {
    throw std::invalid_argument(destinations.back() + " cannot take " + source);
  }
}

int MuMicroInstruction::loadDestinations(const std::vector<std::string>& destinations) {
  int needs = 0;
  for (const std::string& destination : destinations) {
    const MuSymbol* const symbol = _symbols->find(destination);
    if (symbol == nullptr || !symbol->meaning().isDestination()) {
      throw std::invalid_argument("unknown destination " + destination);
    }
    needs |= symbol->needs();
    apply(symbol->meaning());
  }
  return needs;
}

const MuSymbol* MuMicroInstruction::sourceNamed(const std::string& name) const {
  const MuSymbol* const symbol = _symbols->find(name);
  return symbol != nullptr && symbol->asSource().isSource() ? symbol : nullptr;
}

bool MuMicroInstruction::readWhole(const std::string& source, int needs) {
  const MuSymbol* const symbol = sourceNamed(source);
  if (symbol == nullptr) {
    return false;
  }
  const int missing = needs & ~symbol->defines();
  if (missing != 0 && (missing != MuSymbol::ALU || (symbol->defines() & MuSymbol::BUS) == 0)) {
    return false;
  }
  if (missing == MuSymbol::ALU) {
    set(Field::ALUF, (int) ALUFunction::BUS);
  }
  apply(symbol->asSource());
  return true;
}

bool MuMicroInstruction::readOperandAndFunction(const std::string& source, int needs) {
  if ((needs & MuSymbol::L) != 0) {
    return false;
  }
  for (size_t cut = 1; cut < source.size(); cut++) {
    const MuSymbol* const operand  = sourceNamed(source.substr(0, cut));
    const MuSymbol* const function = sourceNamed(source.substr(cut));
    if (operand != nullptr && function != nullptr && (operand->defines() & MuSymbol::BUS) != 0 && function->definesALUOfTheBus()) {
      apply(operand->asSource());
      apply(function->asSource());
      return true;
    }
  }
  return false;
}

void MuMicroInstruction::apply(const MuMeaning& meaning) {
  const int value = meaning.value();
  switch (meaning.type()) {
    case MuSymbolType::R_DESTINATION:
      drive(value < FIRST_S ? BusSource::LOAD_R : BusSource::TASK_SPECIFIC_4, value % FIRST_S);
      break;
    case MuSymbolType::R_SOURCE:
      drive(value < FIRST_S ? BusSource::READ_R : BusSource::TASK_SPECIFIC_3, value % FIRST_S);
      break;
    case MuSymbolType::CONSTANT:
      readConstant(value);
      break;
    case MuSymbolType::MASK_CONSTANT:
      drive((BusSource) (value % BUS_SOURCES), value / BUS_SOURCES);
      break;
    case MuSymbolType::BUS_SOURCE:
      set(Field::BS, value);
      break;
    case MuSymbolType::F1:
    case MuSymbolType::F1_DESTINATION:
    case MuSymbolType::F1_SHIFT:
      set(Field::F1, value);
      break;
    case MuSymbolType::F1_BUS_SOURCE:
      set(Field::BS, (int) BusSource::NONE);
      set(Field::F1, value);
      break;
    case MuSymbolType::F2:
    case MuSymbolType::F2_DESTINATION:
      set(Field::F2, value);
      break;
    case MuSymbolType::F2_BUS_SOURCE:
      set(Field::BS, (int) BusSource::NONE);
      set(Field::F2, value);
      break;
    case MuSymbolType::F2_R_DESTINATION:
      drive(BusSource::LOAD_R, 0);
      set(Field::F2, value);
      break;
    case MuSymbolType::F2_R_SOURCE:
      drive(BusSource::READ_R, 0);
      set(Field::F2, value);
      break;
    case MuSymbolType::MAGIC_SHIFT:
      set(Field::F1, value);
      set(Field::F2, MAGIC_F2);
      break;
    case MuSymbolType::XMAR_DESTINATION:
      set(Field::F1, XMAR_F1);
      set(Field::F2, XMAR_F2);
      break;
    case MuSymbolType::ALUF:
    case MuSymbolType::T_SOURCE:
      set(Field::ALUF, value);
      break;
    case MuSymbolType::L_DESTINATION:
      _loadsL = true;
      break;
    case MuSymbolType::T_DESTINATION:
      _loadsT = true;
      break;
    case MuSymbolType::ILLEGAL:
    case MuSymbolType::ADDRESS:
    case MuSymbolType::L_SOURCE:
    case MuSymbolType::F3:
    case MuSymbolType::F3_DESTINATION:
    case MuSymbolType::F3_SOURCE:
      break;
  }
}

void MuMicroInstruction::drive(BusSource bs, int rselect) {
  set(Field::BS, (int) bs);
  set(Field::RSELECT, rselect);
}

void MuMicroInstruction::readConstant(int address) {
  if (address == MuConstants::ZERO) {
    _readsZero = true;
    return;
  }
  _readsConstant = true;
  set(Field::BS, address % BUS_SOURCES);
  set(Field::RSELECT, address / BUS_SOURCES);
}

void MuMicroInstruction::readDeferredZero() {
  if (_readsZero && !has(Field::BS, (int) BusSource::LOAD_R)) {
    _readsConstant = true;
    set(Field::BS, MuConstants::ZERO);
    set(Field::RSELECT, MuConstants::ZERO);
  }
}

void MuMicroInstruction::refuseShiftsToS() const {
  const bool shifts = has(Field::F1, (int) SpecialFunction1::L_LSH_1) || has(Field::F1, (int) SpecialFunction1::L_RSH_1) || has(Field::F1, (int) SpecialFunction1::L_LCY_8);
  if (shifts && has(Field::BS, (int) BusSource::TASK_SPECIFIC_4) && !_readsConstant) {
    throw std::invalid_argument("an S register is not loaded from the shifter");
  }
}

bool MuMicroInstruction::isSet(Field field) const {
  return _fields.count(field) != 0;
}

bool MuMicroInstruction::has(Field field, int value) const {
  return isSet(field) && _fields.at(field) == value;
}

void MuMicroInstruction::set(Field field, int value) {
  static const std::map<Field, std::string> NAMES = {{Field::RSELECT, "RSELECT"}, {Field::ALUF, "ALUF"}, {Field::BS, "BS"}, {Field::F1, "F1"}, {Field::F2, "F2"}};
  if (_fields.insert({field, value}).first->second != value) {
    throw std::invalid_argument("the microinstruction uses " + NAMES.at(field) + " twice");
  }
}

int MuMicroInstruction::valueOf(Field field) const {
  return isSet(field) ? _fields.at(field) : 0;
}

MicroInstructionDraft MuMicroInstruction::draft() const {
  MicroInstructionDraft draft;
  draft.compute((ALUFunction) valueOf(Field::ALUF));
  if (isSet(Field::F1)) {
    draft.perform((SpecialFunction1) valueOf(Field::F1));
  }
  if (isSet(Field::F2)) {
    draft.perform((SpecialFunction2) valueOf(Field::F2));
  }
  if (_readsConstant) {
    draft.readConstant(valueOf(Field::RSELECT) * BUS_SOURCES + valueOf(Field::BS));
  } else {
    draft.drive((BusSource) valueOf(Field::BS));
    draft.selectR(valueOf(Field::RSELECT));
  }
  if (_loadsT) {
    draft.loadT();
  }
  if (_loadsL) {
    draft.loadL();
  }
  return draft;
}

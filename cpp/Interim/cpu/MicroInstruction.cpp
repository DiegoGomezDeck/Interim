#include "MicroInstruction.hpp"


const MicroInstructionField MicroInstruction::RSEL   = MicroInstructionField(27,  5);
const MicroInstructionField MicroInstruction::ALUF   = MicroInstructionField(23,  4);
const MicroInstructionField MicroInstruction::BS     = MicroInstructionField(20,  BS_WIDTH);
const MicroInstructionField MicroInstruction::F1     = MicroInstructionField(16,  4);
const MicroInstructionField MicroInstruction::F2     = MicroInstructionField(12,  4);
const MicroInstructionField MicroInstruction::LOAD_T = MicroInstructionField(11,  1);
const MicroInstructionField MicroInstruction::LOAD_L = MicroInstructionField(10,  1);
const MicroInstructionField MicroInstruction::NEXT   = MicroInstructionField( 0, 10);

MicroInstruction::MicroInstruction(unsigned int word) :
  _word(word),
  _rsel(RSEL.extractFrom(word)),
  _aluf((ALUFunction) ALUF.extractFrom(word)),
  _bs((BusSource) BS.extractFrom(word)),
  _f1((SpecialFunction1) F1.extractFrom(word)),
  _f2((SpecialFunction2) F2.extractFrom(word)),
  _loadT(LOAD_T.isSetIn(word)),
  _loadL(LOAD_L.isSetIn(word)),
  _next(NEXT.extractFrom(word)),
  _memoryOperation(memoryOperationOf(_f1, _f2, _bs))
{
}

unsigned int MicroInstruction::word() const {
  return _word;
}

int MicroInstruction::rsel() const {
  return _rsel;
}

ALUFunction MicroInstruction::aluf() const {
  return _aluf;
}

BusSource MicroInstruction::bs() const {
  return _bs;
}

SpecialFunction1 MicroInstruction::f1() const {
  return _f1;
}

SpecialFunction2 MicroInstruction::f2() const {
  return _f2;
}

bool MicroInstruction::loadT() const {
  return _loadT;
}

bool MicroInstruction::loadL() const {
  return _loadL;
}

int MicroInstruction::next() const {
  return _next;
}

bool MicroInstruction::hasTaskSpecificF1() const {
  return (int) _f1 >= (int) FIRST_TASK_SPECIFIC_F1;
}

bool MicroInstruction::hasTaskSpecificF2() const {
  return (int) _f2 >= (int) FIRST_TASK_SPECIFIC_F2;
}

bool MicroInstruction::decodesConstant(SpecialFunction1 f1, SpecialFunction2 f2) {
  return f1 == SpecialFunction1::CONSTANT || f2 == SpecialFunction2::CONSTANT;
}

bool MicroInstruction::readsConstant() const {
  return decodesConstant(_f1, _f2);
}

bool MicroInstruction::hasTaskSpecificBS() const {
  return !readsConstant() && (_bs == BusSource::TASK_SPECIFIC_3 || _bs == BusSource::TASK_SPECIFIC_4);
}

bool MicroInstruction::concernsItsTask() const {
  return hasTaskSpecificF1() || hasTaskSpecificF2() || hasTaskSpecificBS() || _f2 == SpecialFunction2::LOAD_MD;
}

bool MicroInstruction::loadsR() const {
  return !readsConstant() && _bs == BusSource::LOAD_R;
}

bool MicroInstruction::readsMD() const {
  return !readsConstant() && _bs == BusSource::READ_MD;
}

bool MicroInstruction::loadsMD() const {
  return _f2 == SpecialFunction2::LOAD_MD && !startsReference();
}

bool MicroInstruction::startsReference() const {
  return _f1 == SpecialFunction1::LOAD_MAR;
}

bool MicroInstruction::startsExtendedReference() const {
  return startsReference() && _f2 == SpecialFunction2::LOAD_MD;
}

bool MicroInstruction::startsRefresh() const {
  return startsReference() && _rsel == R37;
}

MemoryOperation MicroInstruction::memoryOperationOf(SpecialFunction1 f1, SpecialFunction2 f2, BusSource bs) {
  if (f1 == SpecialFunction1::LOAD_MAR) {
    return MemoryOperation::LOAD_MAR;
  }
  if (bs == BusSource::READ_MD && !decodesConstant(f1, f2)) {
    return MemoryOperation::READ_MD;
  }
  return f2 == SpecialFunction2::LOAD_MD ? MemoryOperation::LOAD_MD : MemoryOperation::NONE;
}

MemoryOperation MicroInstruction::memoryOperation() const {
  return _memoryOperation;
}

bool MicroInstruction::switchesTask() const {
  return _f1 == SpecialFunction1::TASK;
}

bool MicroInstruction::loadTFromALU() const {
  switch (aluf()) {
    case ALUFunction::BUS:
    case ALUFunction::BUS_OR_T:
    case ALUFunction::BUS_PLUS_1:
    case ALUFunction::BUS_MINUS_1:
    case ALUFunction::BUS_PLUS_T_PLUS_1:
    case ALUFunction::BUS_PLUS_SKIP:
    case ALUFunction::BUS_DOT_T:
      return true;
    default:
      return false;
  }
}

int MicroInstruction::constantAddress() const {
  return (rsel() << BS_WIDTH) | (int) bs();
}

MicroInstruction MicroInstruction::bsAlone() const {
  return MicroInstruction(BS.wordOf((int) _bs));
}

MicroInstruction MicroInstruction::f1Alone() const {
  return MicroInstruction(F1.wordOf((int) _f1));
}

MicroInstruction MicroInstruction::f2Alone() const {
  return MicroInstruction(F2.wordOf((int) _f2));
}

#include "MicroInstructionDraft.hpp"

#include "cpu/MicroInstructionField.hpp"

#include <stdexcept>


static const std::string RSELECT = "RSELECT";
static const std::string ALUF    = "ALUF";
static const std::string BS      = "BS";
static const std::string F1      = "F1";
static const std::string F2      = "F2";
static const std::string LOAD_T  = "T";
static const std::string LOAD_L  = "L";

static const MicroInstructionField RSELECT_BITS = MicroInstructionField(27,  5);
static const MicroInstructionField ALUF_BITS    = MicroInstructionField(23,  4);
static const MicroInstructionField BS_BITS      = MicroInstructionField(20,  3);
static const MicroInstructionField F1_BITS      = MicroInstructionField(16,  4);
static const MicroInstructionField F2_BITS      = MicroInstructionField(12,  4);
static const MicroInstructionField LOAD_T_BITS  = MicroInstructionField(11,  1);
static const MicroInstructionField LOAD_L_BITS  = MicroInstructionField(10,  1);
static const MicroInstructionField NEXT_BITS    = MicroInstructionField( 0, 10);

static const int BS_VALUES = 8;

MicroInstructionDraft::MicroInstructionDraft() :
  _fields()
{
}

bool MicroInstructionDraft::isFree(const std::string& field) const {
  return _fields.count(field) == 0;
}

void MicroInstructionDraft::claim(const std::string& field, int value) {
  if (!isFree(field)) {
    throw std::invalid_argument("the microinstruction uses " + field + " twice");
  }
  _fields[field] = value;
}

int MicroInstructionDraft::valueOf(const std::string& field, int unclaimed) const {
  return isFree(field) ? unclaimed : _fields.at(field);
}

void MicroInstructionDraft::selectR(int rsel) {
  claim(RSELECT, rsel);
}

void MicroInstructionDraft::compute(ALUFunction aluf) {
  claim(ALUF, (int) aluf);
}

void MicroInstructionDraft::drive(BusSource bs) {
  claim(BS, (int) bs);
}

void MicroInstructionDraft::perform(SpecialFunction1 f1) {
  claim(F1, (int) f1);
}

void MicroInstructionDraft::perform(SpecialFunction2 f2) {
  claim(F2, (int) f2);
}

void MicroInstructionDraft::loadT() {
  claim(LOAD_T, 1);
}

void MicroInstructionDraft::loadL() {
  claim(LOAD_L, 1);
}

void MicroInstructionDraft::readConstant(int address) {
  claim(BS, address % BS_VALUES);
  selectR(address / BS_VALUES);
  if (isFree(F1)) {
    perform(SpecialFunction1::CONSTANT);
  } else {
    perform(SpecialFunction2::CONSTANT);
  }
}

bool MicroInstructionDraft::performs(SpecialFunction1 f1) const {
  return valueOf(F1, 0) == (int) f1;
}

bool MicroInstructionDraft::performs(SpecialFunction2 f2) const {
  return valueOf(F2, 0) == (int) f2;
}

bool MicroInstructionDraft::readsConstant() const {
  return performs(SpecialFunction1::CONSTANT) || performs(SpecialFunction2::CONSTANT);
}

bool MicroInstructionDraft::selectsR(int rsel) const {
  return valueOf(RSELECT, 0) == rsel;
}

bool MicroInstructionDraft::readsMD() const {
  return !readsConstant() && valueOf(BS, (int) BusSource::NONE) == (int) BusSource::READ_MD;
}

unsigned int MicroInstructionDraft::word(int next) const {
  return RSELECT_BITS.wordOf(valueOf(RSELECT, 0)) | ALUF_BITS.wordOf(valueOf(ALUF, 0)) | BS_BITS.wordOf(valueOf(BS, (int) BusSource::NONE)) |
         F1_BITS.wordOf(valueOf(F1, 0)) | F2_BITS.wordOf(valueOf(F2, 0)) | LOAD_T_BITS.wordOf(valueOf(LOAD_T, 0)) | LOAD_L_BITS.wordOf(valueOf(LOAD_L, 0)) |
         NEXT_BITS.wordOf(next);
}

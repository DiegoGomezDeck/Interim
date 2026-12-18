#include "EmulatorFunctions.hpp"

#include "cpu/RAMRelatedFunctions.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


const Word16Field EmulatorFunctions::BUS_0       = Word16Field(15, 1);
const Word16Field EmulatorFunctions::BUS_5_TO_7  = Word16Field( 8, 3);
const Word16Field EmulatorFunctions::BUS_15      = Word16Field( 0, 1);
const Word16Field EmulatorFunctions::IR_0        = Word16Field(15, 1);
const Word16Field EmulatorFunctions::IR_1_TO_2   = Word16Field(13, 2);
const Word16Field EmulatorFunctions::IR_3_TO_4   = Word16Field(11, 2);
const Word16Field EmulatorFunctions::IR_3_TO_7   = Word16Field( 8, 5);
const Word16Field EmulatorFunctions::IR_4_TO_7   = Word16Field( 8, 4);
const Word16Field EmulatorFunctions::IR_5        = Word16Field(10, 1);
const Word16Field EmulatorFunctions::IR_5_TO_7   = Word16Field( 8, 3);
const Word16Field EmulatorFunctions::IR_6_TO_7   = Word16Field( 8, 2);
const Word16Field EmulatorFunctions::IR_8        = Word16Field( 7, 1);
const Word16Field EmulatorFunctions::IR_8_TO_9   = Word16Field( 6, 2);
const Word16Field EmulatorFunctions::IR_8_TO_15  = Word16Field( 0, 8);
const Word16Field EmulatorFunctions::IR_10_TO_11 = Word16Field( 4, 2);
const Word16Field EmulatorFunctions::IR_12       = Word16Field( 3, 1);
const Word16Field EmulatorFunctions::IR_13_TO_15 = Word16Field( 0, 3);

EmulatorFunctions::EmulatorFunctions(const ControlMemoryConfiguration* configuration) :
  _configuration(configuration),
  _shifter(),
  _noEthernet(),
  _ethernet(&_noEthernet),
  _softwareBootRequested(false),
  _sRegisterBank(0)
{
}

void EmulatorFunctions::configure(const ControlMemoryConfiguration* configuration) {
  _configuration = configuration;
}

void EmulatorFunctions::connectEthernet(EthernetInterface* ethernet) {
  _ethernet = ethernet;
}

bool EmulatorFunctions::isEmulated(const MicroInstruction& instruction) const {
  return (!instruction.hasTaskSpecificF1() || isEmulated(instruction.f1())) && instruction.f1() != SpecialFunction1::BLOCK &&
         (!instruction.hasTaskSpecificF2() || isEmulated(instruction.f2()));
}

bool EmulatorFunctions::isEmulated(SpecialFunction1 f1) const {
  return f1 == ESRB || f1 == RSNF || f1 == STARTF || RAMRelatedFunctions::isRAMRelated(f1);
}

int EmulatorFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  if (instruction.f2() == ACSOURCE) {
    return accumulator(instruction, IR_1_TO_2.extractFrom(registers.ir()));
  }
  if (instruction.f2() == ACDEST || instruction.f2() == LOAD_DNS) {
    return accumulator(instruction, IR_3_TO_4.extractFrom(registers.ir()));
  }
  return instruction.rsel();
}

int EmulatorFunctions::accumulator(const MicroInstruction& instruction, int irField) const {
  return (instruction.rsel() & ~ACCUMULATOR_BITS) | (irField ^ ACCUMULATOR_BITS);
}

unsigned short EmulatorFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  if (instruction.bs() == LOAD_SLOCATION) {
    loadableRegisters->loadS(_sRegisterBank, instruction.rsel(), loadableRegisters->m());
    return ALL_ONES;
  }
  if (instruction.rsel() == LREG) {
    return loadableRegisters->m();
  }
  return loadableRegisters->s(_sRegisterBank, instruction.rsel());
}

unsigned short EmulatorFunctions::f1BusSource(const MicroInstruction& instruction) const {
  return instruction.f1() == RSNF ? _ethernet->rsnf() : ALL_ONES;
}

void EmulatorFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  if (f1 == ESRB) {
    _sRegisterBank = _configuration->sRegisterBank(bus);
  }
  if (f1 == STARTF) {
    startf(bus);
  }
}

void EmulatorFunctions::startf(unsigned short bus) {
  if ((bus & SOFTWARE_BOOT) != 0) {
    _softwareBootRequested = true;
  }
  if (bus == ORBIT || bus == TRIDENT_OUTPUT || bus == TRIDENT_INPUT) {
    throw std::logic_error("STARTF for the Orbit and the Trident not emulated yet");
  }
  if (bus >= 1 && bus <= ETHERNET_COMMANDS) {
    _ethernet->startf(bus);
  }
}

int EmulatorFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  const int modifier = modify(instruction.f2(), bus, loadableRegisters->ir());
  if (instruction.f2() == LOAD_IR) {
    loadableRegisters->loadIR(bus);
    loadableRegisters->loadSKIP(false);
  }
  if (instruction.f2() == LOAD_DNS) {
    doNovelShifts(instruction, loadableRegisters);
  }
  if (instruction.f2() == MAGIC) {
    doMagicShifts(instruction, loadableRegisters);
  }
  return modifier;
}

bool EmulatorFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return instruction.f2() == LOAD_DNS || instruction.f2() == MAGIC;
}

void EmulatorFunctions::doNovelShifts(const MicroInstruction& instruction, Registers* registers) const {
  const bool           carryIn = carryOfFunction(registers->ir(), carryOfCY(registers->ir(), registers->carry()), registers->aluc0());
  const unsigned short result  = _shifter.rotate(instruction.f1(), registers->l(), carryIn);
  const bool           carry   = _shifter.rotatedCarry(instruction.f1(), registers->l(), carryIn);
  registers->loadSKIP(skips(registers->ir(), result, carry));
  if (!IR_12.isSetIn(registers->ir())) {
    registers->loadR(rsel(instruction, *registers), result);
    registers->loadCARRY(carry);
  }
}

void EmulatorFunctions::doMagicShifts(const MicroInstruction& instruction, Registers* registers) const {
  if (instruction.bs() == BusSource::LOAD_R && !instruction.readsConstant()) {
    registers->loadR(rsel(instruction, *registers), _shifter.magic(instruction.f1(), registers->l(), registers->t()));
  }
}

bool EmulatorFunctions::skips(unsigned short ir, unsigned short result, bool carry) const {
  switch (IR_13_TO_15.extractFrom(ir)) {
    case SKP:
      return true;
    case SZC:
      return !carry;
    case SNC:
      return carry;
    case SZR:
      return result == 0;
    case SNR:
      return result != 0;
    case SEZ:
      return result == 0 || !carry;
    case SBN:
      return result != 0 && carry;
    default:
      return false;
  }
}

bool EmulatorFunctions::carryOfCY(unsigned short ir, bool carry) const {
  switch (IR_10_TO_11.extractFrom(ir)) {
    case CY_Z:
      return false;
    case CY_O:
      return true;
    case CY_C:
      return !carry;
    default:
      return carry;
  }
}

bool EmulatorFunctions::carryOfFunction(unsigned short ir, bool carry, bool aluc0) const {
  switch (IR_5_TO_7.extractFrom(ir)) {
    case COM:
    case MOV:
    case AND:
      return carry;
    default:
      return carry != aluc0;
  }
}

void EmulatorFunctions::block() {
  throw std::logic_error("the emulator task cannot be blocked");
}

void EmulatorFunctions::switchedTo() {
}

bool EmulatorFunctions::isEmulated(SpecialFunction2 f2) const {
  return f2 == BUSODD || f2 == MAGIC || f2 == LOAD_DNS || f2 == ACDEST || f2 == LOAD_IR || f2 == IDISP || f2 == ACSOURCE;
}

unsigned short EmulatorFunctions::disp(unsigned short ir) const {
  const int displacement = IR_8_TO_15.extractFrom(ir);
  if (IR_6_TO_7.extractFrom(ir) == 0 || !IR_8.isSetIn(ir)) {
    return Word16::fromInt(displacement);
  }
  return Word16::fromInt(BUS_0_TO_7 | displacement);
}

int EmulatorFunctions::modify(SpecialFunction2 f2, unsigned short bus, unsigned short ir) const {
  if (f2 == BUSODD) {
    return BUS_15.extractFrom(bus);
  }
  if (f2 == LOAD_IR) {
    return firstLevelDispatch(bus);
  }
  if (f2 == IDISP) {
    return idisp(ir);
  }
  if (f2 == ACSOURCE) {
    return acsource(ir);
  }
  return NONE;
}

int EmulatorFunctions::firstLevelDispatch(unsigned short bus) const {
  return (BUS_0.isSetIn(bus) ? NEXT_6 : NONE) | BUS_5_TO_7.extractFrom(bus);
}

int EmulatorFunctions::idisp(unsigned short ir) const {
  if (IR_0.isSetIn(ir)) {
    return shComplement(ir);
  }
  switch (IR_1_TO_2.extractFrom(ir)) {
    case JUMP_GROUP:
      return IR_3_TO_4.extractFrom(ir);
    case LDA:
      return LDA_DISPATCH;
    case STA:
      return STA_DISPATCH;
    default:
      return idispOfIR4To7(IR_4_TO_7.extractFrom(ir));
  }
}

int EmulatorFunctions::idispOfIR4To7(int ir4To7) const {
  switch (ir4To7) {
    case 0:
      return 1;
    case 1:
      return 0;
    case CONVERT_IR_4_TO_7:
      return CONVERT_DISPATCH;
    case CONVERT_DISPATCH:
      return CONVERT_IR_4_TO_7;
    default:
      return ir4To7;
  }
}

int EmulatorFunctions::shComplement(unsigned short ir) const {
  return SH_COMPLEMENT - IR_8_TO_9.extractFrom(ir);
}

int EmulatorFunctions::acsource(unsigned short ir) const {
  if (IR_0.isSetIn(ir)) {
    return shComplement(ir);
  }
  if (IR_1_TO_2.extractFrom(ir) != AUGMENTED) {
    return IR_5.extractFrom(ir);
  }
  return acsourceOfIR3To7(IR_3_TO_7.extractFrom(ir));
}

int EmulatorFunctions::acsourceOfIR3To7(int ir3To7) const {
  switch (ir3To7) {
    case CYCLE:
      return 2;
    case 1:
      return 5;
    case NOPAR:
      return 3;
    case 3:
      return 6;
    case 4:
      return 7;
    case JSRII:
    case JSRIS:
      return 4;
    case CONVERT_IR_3_TO_7:
      return 1;
    case SWAT:
      return SWAT_DISPATCH;
    default:
      return TRAP_DISPATCH;
  }
}

void EmulatorFunctions::executing() {
}

bool EmulatorFunctions::isSoftwareBootRequested() const {
  return _softwareBootRequested;
}

void EmulatorFunctions::clearSoftwareBootRequest() {
  _softwareBootRequested = false;
}

void EmulatorFunctions::resetSRegisterBank() {
  _sRegisterBank = 0;
}

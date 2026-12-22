#include "DiskFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "words/Word16.hpp"


DiskFunctions::DiskFunctions(DiskController* controller) :
  _controller(controller)
{
}

bool DiskFunctions::isEmulated(const MicroInstruction& instruction) const {
  return true;
}

int DiskFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short DiskFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return instruction.bs() == READ_KSTAT ? _controller->kstat() : _controller->kdata();
}

unsigned short DiskFunctions::busAND(const MicroInstruction& instruction) {
  return Word16::ALL_ONES;
}

int DiskFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  if (f1 == LOAD_KDATA) {
    _controller->loadKDATA(bus);
  } else if (f1 == LOAD_KADR) {
    _controller->loadKADR(bus);
  } else if (f1 == LOAD_KCOMM) {
    _controller->loadKCOMM(bus);
  } else if (f1 == CLRSTAT) {
    _controller->clrstat();
  } else if (f1 == INCRECNO) {
    _controller->increcno();
  } else if (f1 == LOAD_KSTAT) {
    _controller->loadKSTAT(bus);
  } else if (f1 == STROBE) {
    _controller->strobe();
  }
  return AddressModifier::NONE;
}

int DiskFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  return initModifier() | diskCondition(instruction.f2());
}

bool DiskFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return false;
}

int DiskFunctions::diskCondition(SpecialFunction2 f2) const {
  if (f2 == INIT) {
    return AddressModifier::NONE;
  }
  if (f2 == RWC) {
    return _controller->rwc();
  }
  if (f2 == RECNO) {
    return _controller->recno();
  }
  if (f2 == XFRDAT) {
    return condition(_controller->xfrdat());
  }
  if (f2 == SWRNRDY) {
    return condition(_controller->swrnrdy());
  }
  if (f2 == NFER) {
    return condition(_controller->nfer());
  }
  if (f2 == STROBON) {
    return condition(_controller->strobon());
  }
  return AddressModifier::NONE;
}

int DiskFunctions::condition(bool flag) const {
  return flag ? ONE : AddressModifier::NONE;
}

void DiskFunctions::executing() {
}

#include "EthernetFunctions.hpp"


EthernetFunctions::EthernetFunctions(EthernetController* controller) :
  _controller(controller)
{
}

bool EthernetFunctions::isEmulated(const MicroInstruction& instruction) const {
  const bool bsEmulated = !instruction.hasTaskSpecificBS() || instruction.bs() == EIDFCT;
  const bool f1Emulated = !instruction.hasTaskSpecificF1() || instruction.f1() == EILFCT || instruction.f1() == EPFCT || instruction.f1() == EWFCT;
  const bool f2Emulated = !instruction.hasTaskSpecificF2() || instruction.f2() != SpecialFunction2::TASK_SPECIFIC_17;
  return bsEmulated && f1Emulated && f2Emulated;
}

int EthernetFunctions::rsel(const MicroInstruction& instruction, const Registers& registers) const {
  return instruction.rsel();
}

unsigned short EthernetFunctions::busSource(const MicroInstruction& instruction, Registers* registers) {
  return _controller->readInputFIFO();
}

unsigned short EthernetFunctions::f1BusSource(const MicroInstruction& instruction) const {
  if (instruction.f1() == EILFCT) {
    return _controller->lookInputFIFO();
  }
  if (instruction.f1() == EPFCT) {
    return _controller->status();
  }
  return ALL_ONES;
}

void EthernetFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  if (f1 == EPFCT) {
    _controller->resetInterface();
  } else if (f1 == EWFCT) {
    _controller->enableCountdownWakeup();
  }
}

int EthernetFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* registers) {
  switch (instruction.f2()) {
    case EODFCT:
      _controller->writeOutputFIFO(bus);
      return NONE;
    case EOSFCT:
      _controller->startOutput();
      return NONE;
    case ERBFCT:
      return _controller->iocmd() << IOCMD_SHIFT;
    case EEFCT:
      _controller->endTransmission();
      return NONE;
    case EBFCT:
      return ebfct();
    case ECBFCT:
      return _controller->fifoEmpty() ? NONE : NEXT_7;
    case EISFCT:
      _controller->startInput();
      return NONE;
    default:
      return NONE;
  }
}

int EthernetFunctions::ebfct() const {
  const bool attention = _controller->dataLate() || _controller->iocmd() != 0 || _controller->operationDone();
  return (attention ? NEXT_7 : NONE) | (_controller->collision() ? NEXT_6 : NONE);
}

bool EthernetFunctions::replacesLoadR(const MicroInstruction& instruction) const {
  return false;
}

void EthernetFunctions::block() {
  _controller->blockEther();
}

void EthernetFunctions::switchedTo() {
}

void EthernetFunctions::executing() {
  _controller->etherRunning();
}

#include "EthernetFunctions.hpp"

#include "cpu/AddressModifier.hpp"
#include "words/Word16.hpp"


EthernetFunctions::EthernetFunctions(EthernetController* controller) :
  _controller(controller)
{
}

bool EthernetFunctions::isEmulated(const MicroInstruction& instruction) const {
  return !instruction.hasTaskSpecificBS() || instruction.bs() == EIDFCT;
}

void EthernetFunctions::answer(const MicroInstruction& instruction, const Registers& registers, TaskAnswers* answers) {
  if (!isEmulated(instruction)) {
    answers->refuse();
    return;
  }
  answers->andOntoTheBUS(busAND(instruction));
}

unsigned short EthernetFunctions::executeBS(const MicroInstruction& instruction, Registers* loadableRegisters) {
  return _controller->readInputFIFO();
}

unsigned short EthernetFunctions::busAND(const MicroInstruction& instruction) {
  if (instruction.f1() == EILFCT) {
    return _controller->lookInputFIFO();
  }
  if (instruction.f1() == EPFCT) {
    return _controller->status();
  }
  return Word16::ALL_ONES;
}

int EthernetFunctions::executeF1(SpecialFunction1 f1, unsigned short bus) {
  if (f1 == EPFCT) {
    _controller->resetInterface();
  } else if (f1 == EWFCT) {
    _controller->enableCountdownWakeup();
  }
  return AddressModifier::NONE;
}

int EthernetFunctions::executeF2(const MicroInstruction& instruction, unsigned short bus, Registers* loadableRegisters) {
  const SpecialFunction2 f2 = instruction.f2();
  if (f2 == EODFCT) {
    _controller->writeOutputFIFO(bus);
  } else if (f2 == EOSFCT) {
    _controller->startOutput();
  } else if (f2 == ERBFCT) {
    return _controller->iocmd() << IOCMD_SHIFT;
  } else if (f2 == EEFCT) {
    _controller->endTransmission();
  } else if (f2 == EBFCT) {
    return ebfct();
  } else if (f2 == ECBFCT) {
    return _controller->fifoEmpty() ? AddressModifier::NONE : AddressModifier::NEXT_7;
  } else if (f2 == EISFCT) {
    _controller->startInput();
  }
  return AddressModifier::NONE;
}

int EthernetFunctions::ebfct() const {
  return (_controller->post() ? AddressModifier::NEXT_7 : AddressModifier::NONE) | (_controller->collision() ? AddressModifier::NEXT_6 : AddressModifier::NONE);
}

void EthernetFunctions::block() {
  _controller->blockEther();
}

void EthernetFunctions::switchedTo() {
}

void EthernetFunctions::executing() {
  _controller->etherRunning();
}

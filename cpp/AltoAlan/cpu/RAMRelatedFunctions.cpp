#include "RAMRelatedFunctions.hpp"

#include "words/Word16.hpp"


RAMRelatedFunctions::RAMRelatedFunctions(ControlRAM* controlRAM) :
  _controlRAM(controlRAM),
  _writesRAM(false),
  _readsRAM(false)
{
}

bool RAMRelatedFunctions::isRAMRelated(SpecialFunction1 f1) {
  return f1 == WRTRAM || f1 == RDRAM;
}

void RAMRelatedFunctions::executeF1(SpecialFunction1 f1) {
  _writesRAM = f1 == WRTRAM;
  _readsRAM  = f1 == RDRAM;
}

unsigned short RAMRelatedFunctions::completeRDRAM(unsigned short bus) {
  if (!_readsRAM) {
    return bus;
  }
  _readsRAM = false;
  return Word16::fromInt(bus & _controlRAM->readHalfword());
}

void RAMRelatedFunctions::completeWRTRAM(unsigned short m, unsigned short aluOutput) {
  if (_writesRAM) {
    _controlRAM->write(m, aluOutput);
    _writesRAM = false;
  }
}

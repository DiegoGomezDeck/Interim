#include "RAMRelatedFunctions.hpp"


RAMRelatedFunctions::RAMRelatedFunctions(ControlRAM* controlRAM) :
  _controlRAM(controlRAM),
  _writesRAM(false)
{
}

bool RAMRelatedFunctions::isRAMRelated(SpecialFunction1 f1) {
  return f1 == WRTRAM;
}

void RAMRelatedFunctions::executeF1(SpecialFunction1 f1) {
  _writesRAM = f1 == WRTRAM;
}

void RAMRelatedFunctions::completeWRTRAM(unsigned short m, unsigned short aluOutput) {
  if (_writesRAM) {
    _controlRAM->write(m, aluOutput);
    _writesRAM = false;
  }
}

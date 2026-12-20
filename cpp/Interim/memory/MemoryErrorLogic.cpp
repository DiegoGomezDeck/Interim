#include "MemoryErrorLogic.hpp"

#include "words/Word16.hpp"


MemoryErrorLogic::MemoryErrorLogic() :
  _mear(0)
{
}

void MemoryErrorLogic::reference(int address) {
  _mear = Word16::fromInt(address);
}

unsigned short MemoryErrorLogic::readMEAR() const {
  return _mear;
}

unsigned short MemoryErrorLogic::readMESR() const {
  return ERROR_FREE_MESR;
}

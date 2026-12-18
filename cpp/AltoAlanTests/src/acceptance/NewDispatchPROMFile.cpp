#include "NewDispatchPROMFile.hpp"

#include "acceptance/AltoIIPROMs.hpp"


NewDispatchPROMFile::NewDispatchPROMFile() :
  _proms(AltoIIPROMs::dispatchFolder()),
  _chip(),
  _prom(&_proms, &_chip)
{
}

const DispatchMemory* NewDispatchPROMFile::prom() const {
  return &_prom;
}

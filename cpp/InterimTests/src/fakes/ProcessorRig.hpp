#ifndef ProcessorRig_hpp
#define ProcessorRig_hpp

#include "cpu/DispatchMemory.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/Processor.hpp"
#include "cpu/ThreeKRAMConfiguration.hpp"
#include "fakes/ConstantMemoryFake.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/MicroInstructionMemoryFake.hpp"
#include "memory/AltoIMainMemory.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/AltoIIXMSystemType.hpp"
#include "system/AltoISystemType.hpp"


class ProcessorRig {
private:
  const AltoIIXMSystemType     _altoIIXM;
  const AltoISystemType        _altoI;
  const OneKRAMConfiguration   _oneKRAM;
  const ThreeKRAMConfiguration _threeKRAM;
  const NoDispatchPROM         _noDispatchPROM;
  MicroInstructionMemoryFake   _microcode;
  ConstantMemoryFake           _constants;
  IOAreaFake                   _devices;
  XMMainMemory                 _mainMemory;
  AltoIMainMemory              _altoIMainMemory;

public:
  ProcessorRig() :
  _altoIIXM(),
  _altoI(),
  _oneKRAM(),
  _threeKRAM(),
  _noDispatchPROM(),
  _microcode(),
  _constants(),
  _devices(),
  _mainMemory(&_devices),
  _altoIMainMemory(&_devices)
  {
  }

  ProcessorRig(const ProcessorRig&) = delete;

  ProcessorRig& operator=(const ProcessorRig&) = delete;

  void store(int address, unsigned int word) {
    _microcode.store(address, word);
  }

  void storeConstant(int address, unsigned short constant) {
    _constants.store(address, constant);
  }

  int lastRead() const {
    return _microcode.lastRead();
  }

  XMMainMemory& mainMemory() {
    return _mainMemory;
  }

  AltoIMainMemory& altoIMainMemory() {
    return _altoIMainMemory;
  }

  Processor processor() {
    return processorDispatchedBy(_noDispatchPROM);
  }

  Processor processorDispatchedBy(const DispatchMemory& dispatch) {
    return Processor(&_microcode, &_constants, &_mainMemory, &_altoIIXM, &_oneKRAM, &dispatch);
  }

  Processor processorWithThreeKRAM() {
    return Processor(&_microcode, &_constants, &_mainMemory, &_altoIIXM, &_threeKRAM, &_noDispatchPROM);
  }

  Processor altoIProcessor() {
    return Processor(&_microcode, &_constants, &_altoIMainMemory, &_altoI, &_oneKRAM, &_noDispatchPROM);
  }

};


#endif

#ifndef AltoHardwareRig_hpp
#define AltoHardwareRig_hpp

#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/DispatchMemory.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/NoDispatchPROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "cpu/SystemType.hpp"
#include "fakes/AllOnesConstantMemoryFake.hpp"
#include "fakes/IOAreaFake.hpp"
#include "fakes/TridentBoard.hpp"
#include "memory/IOArea.hpp"
#include "memory/MainMemory.hpp"
#include "memory/XMMainMemory.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystemType.hpp"


class AltoHardwareRig {
private:
  const AltoIIXMSystemType            _altoIIXM;
  const OneKRAMConfiguration          _oneKRAM;
  const NoDispatchPROM                _noDispatchPROM;
  const AllOnesConstantMemoryFake     _constants;
  const MicroInstructionMemory* const _microcode;
  IOAreaFake                          _ioArea;
  XMMainMemory                        _mainMemory;

  AltoHardware alto(const SystemType* systemType, MainMemory* mainMemory, const ControlMemoryConfiguration* controlMemory, const DispatchMemory* dispatch, int hostAddress, bool tridentBoard) {
    return AltoHardware(_microcode, &_constants, mainMemory, systemType, controlMemory, dispatch, hostAddress, tridentBoard);
  }

public:
  explicit AltoHardwareRig(const MicroInstructionMemory* microcode) :
    _altoIIXM(),
    _oneKRAM(),
    _noDispatchPROM(),
    _constants(),
    _microcode(microcode),
    _ioArea(),
    _mainMemory(&_ioArea)
  {
  }

  AltoHardwareRig(const MicroInstructionMemory* microcode, IOArea* ioArea) :
    _altoIIXM(),
    _oneKRAM(),
    _noDispatchPROM(),
    _constants(),
    _microcode(microcode),
    _ioArea(),
    _mainMemory(ioArea)
  {
  }

  AltoHardwareRig(const AltoHardwareRig&) = delete;

  AltoHardwareRig& operator=(const AltoHardwareRig&) = delete;

  XMMainMemory& mainMemory() {
    return _mainMemory;
  }

  AltoHardware alto() {
    return altoOnHostAddress(AltoHardware::DEFAULT_HOST_ADDRESS);
  }

  AltoHardware altoOnHostAddress(int hostAddress) {
    return alto(&_altoIIXM, &_mainMemory, &_oneKRAM, &_noDispatchPROM, hostAddress, TridentBoard::NONE);
  }

  AltoHardware altoWithTrident() {
    return altoWithTridentOnHostAddress(AltoHardware::DEFAULT_HOST_ADDRESS);
  }

  AltoHardware altoWithTridentOnHostAddress(int hostAddress) {
    return alto(&_altoIIXM, &_mainMemory, &_oneKRAM, &_noDispatchPROM, hostAddress, TridentBoard::CONNECTED);
  }

  AltoHardware altoWith(const ControlMemoryConfiguration* controlMemory) {
    return alto(&_altoIIXM, &_mainMemory, controlMemory, &_noDispatchPROM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  }

  AltoHardware altoWith(const DispatchMemory* dispatch) {
    return alto(&_altoIIXM, &_mainMemory, &_oneKRAM, dispatch, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  }

  AltoHardware altoOf(const SystemType* systemType, MainMemory* mainMemory) {
    return alto(systemType, mainMemory, &_oneKRAM, &_noDispatchPROM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE);
  }

};


#endif

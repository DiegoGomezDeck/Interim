#ifndef AltoSystemROMs_hpp
#define AltoSystemROMs_hpp

#include "cpu/ConstantROM.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "system/AltoSystem.hpp"


class AltoSystemROMs {
private:
  const ROMFolderPROMs      _proms;
  const MicroInstructionROM _microcode;
  const ConstantROM         _constants;
  const DispatchPROM        _dispatch;

public:
  explicit AltoSystemROMs(const AltoSystem* system);

  AltoSystemROMs(const AltoSystemROMs&) = delete;

  AltoSystemROMs& operator=(const AltoSystemROMs&) = delete;

  const MicroInstructionROM* microcode() const;

  const ConstantROM* constants() const;

  const DispatchPROM* dispatch() const;

};


#endif

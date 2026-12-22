#ifndef AltoRig_hpp
#define AltoRig_hpp

#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "system/Alto.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"


class AltoRig {
private:
  const AltoIIXMSystem       _altoIIXM;
  const OneKRAMConfiguration _oneKRAM;
  const PROMImagesFake       _proms;

  Alto alto(int hostAddress, const AltoBoards& boards) const {
    return Alto(&_proms, &_altoIIXM, &_oneKRAM, hostAddress, boards);
  }

public:
  AltoRig() :
    AltoRig(AltoIIPROMImagesFake::running())
  {
  }

  explicit AltoRig(const MicroInstructionMemory& microcode) :
    AltoRig(AltoIIPROMImagesFake::holding(microcode))
  {
  }

  explicit AltoRig(const PROMImagesFake& proms) :
    _altoIIXM(),
    _oneKRAM(),
    _proms(proms)
  {
  }

  AltoRig(const AltoRig&) = delete;

  AltoRig& operator=(const AltoRig&) = delete;

  Alto alto() const {
    return altoOnHostAddress(AltoHardware::DEFAULT_HOST_ADDRESS);
  }

  Alto altoOnHostAddress(int hostAddress) const {
    return alto(hostAddress, AltoBoards::none());
  }

  Alto altoWithTrident() const {
    return alto(AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::withTrident());
  }

  Alto altoWithOrbit() const {
    return alto(AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::withOrbit());
  }

};


#endif

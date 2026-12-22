#ifndef AltoRig_hpp
#define AltoRig_hpp

#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "fakes/AltoIIPROMImagesFake.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/PROMImagesFake.hpp"
#include "fakes/TridentBoard.hpp"
#include "system/Alto.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"


class AltoRig {
private:
  const AltoIIXMSystem       _altoIIXM;
  const OneKRAMConfiguration _oneKRAM;
  const PROMImagesFake       _proms;

  Alto alto(int hostAddress, bool tridentBoard, bool orbitBoard) const {
    return Alto(&_proms, &_altoIIXM, &_oneKRAM, hostAddress, tridentBoard, orbitBoard);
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
    return alto(hostAddress, TridentBoard::NONE, OrbitBoard::NONE);
  }

  Alto altoWithTrident() const {
    return alto(AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::CONNECTED, OrbitBoard::NONE);
  }

  Alto altoWithOrbit() const {
    return alto(AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::CONNECTED);
  }

};


#endif

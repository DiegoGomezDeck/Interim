#include "MicrocodeRun.hpp"

#include "microcode/Task.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "words/Word16.hpp"

#include <stdexcept>


static const int       TICKS       = 2;
static const long long MOST_CYCLES = 20 * AltoTiming::CYCLES_PER_SECOND;
static const int       REGISTERS   = 32;
static const int       SOME_WORD   = 0123456;

MicrocodeRun::MicrocodeRun(const PROMImages* proms, int reportAddress) :
  _altoIIXM(),
  _oneKRAM(),
  _alto(proms, &_altoIIXM, &_oneKRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none()),
  _reportAddress(reportAddress),
  _finishedCycle(0)
{
  fillRegisters();
}

void MicrocodeRun::fillRegisters() {
  for (int rsel = 0; rsel < REGISTERS; rsel++) {
    _alto.machine()->loadableRegisters().loadR(rsel, Word16::fromInt(SOME_WORD * (rsel + 1)));
    _alto.machine()->loadableRegisters().loadS(0, rsel, Word16::fromInt(SOME_WORD - rsel));
  }
}

Alto* MicrocodeRun::alto() {
  return &_alto;
}

const FrameBuffer& MicrocodeRun::frameBuffer() const {
  return _alto.frameBuffer();
}

unsigned short MicrocodeRun::wordAt(int address) const {
  return _alto.mainMemory()->read(address, Task::EMULATOR, false);
}

void MicrocodeRun::run(int cycles) {
  for (int ran = 0; ran < cycles; ran += FEW_CYCLES) {
    _alto.run(FEW_CYCLES);
    if (_finishedCycle == 0 && isFinished()) {
      _finishedCycle = _alto.cycles();
    }
  }
  if (_alto.isHalted() || _alto.cycles() > MOST_CYCLES) {
    throw std::runtime_error("the microcode does not finish");
  }
}

bool MicrocodeRun::isFinished() const {
  return wordAt(_reportAddress) == Word16::ALL_ONES;
}

long long MicrocodeRun::finishedCycle() const {
  return _finishedCycle;
}

long long MicrocodeRun::ticks() const {
  return (long long) wordAt(_reportAddress + TICKS) << Word16::BITS | wordAt(_reportAddress + TICKS + 1);
}

#include "SieveRun.hpp"

#include "display/FrameBuffer.hpp"
#include "microcode/Task.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "timing/AltoTiming.hpp"
#include "words/Word16.hpp"

#include <bitset>
#include <numeric>
#include <stdexcept>


static const int            FINISHED     = 01000;
static const int            PASS_COUNT   = 01001;
static const int            TICKS        = 01002;
static const int            SIEVE        = 0100000 - SieveRun::SIEVE_WORDS;
static const int            FEW_CYCLES   = 8;
static const long long      MOST_CYCLES  = 10 * AltoTiming::CYCLES_PER_SECOND;
static const int            FRAME_CYCLES = 2 * AltoTiming::FIELD_CYCLES;
static const unsigned short LEFTMOST_BIT = 0100000;
static const int            REGISTERS    = 32;
static const int            SOME_WORD    = 0123456;

SieveRun::SieveRun(const PROMImages* proms) :
  _altoIIXM(),
  _oneKRAM(),
  _alto(proms, &_altoIIXM, &_oneKRAM, AltoHardware::DEFAULT_HOST_ADDRESS, AltoBoards::none()),
  _finishedCycle(0)
{
  fillRegisters();
}

void SieveRun::fillRegisters() {
  for (int rsel = 0; rsel < REGISTERS; rsel++) {
    _alto.machine()->loadableRegisters().loadR(rsel, Word16::fromInt(SOME_WORD * (rsel + 1)));
    _alto.machine()->loadableRegisters().loadS(0, rsel, Word16::fromInt(SOME_WORD - rsel));
  }
}

Alto* SieveRun::alto() {
  return &_alto;
}

unsigned short SieveRun::wordAt(int address) const {
  return _alto.mainMemory()->read(address, Task::EMULATOR, false);
}

int SieveRun::passCount() const {
  return wordAt(PASS_COUNT);
}

bool SieveRun::isFinished() const {
  return wordAt(FINISHED) == Word16::ALL_ONES;
}

long long SieveRun::ticks() const {
  return (long long) wordAt(TICKS) << Word16::BITS | wordAt(TICKS + 1);
}

long long SieveRun::finishedCycle() const {
  return _finishedCycle;
}

void SieveRun::run(int cycles) {
  for (int ran = 0; ran < cycles; ran += FEW_CYCLES) {
    _alto.run(FEW_CYCLES);
    if (_finishedCycle == 0 && isFinished()) {
      _finishedCycle = _alto.cycles();
    }
  }
  if (_alto.isHalted() || _alto.cycles() > MOST_CYCLES) {
    throw std::runtime_error("the sieve does not finish");
  }
}

void SieveRun::runUntilPassCount(int passes) {
  while (passCount() != passes) {
    run(FEW_CYCLES);
  }
}

std::vector<unsigned short> SieveRun::sieve() const {
  std::vector<unsigned short> words;
  for (int word = 0; word < SIEVE_WORDS; word++) {
    words.push_back(wordAt(SIEVE + word));
  }
  return words;
}

std::vector<unsigned short> SieveRun::screen() const {
  std::vector<unsigned short> words;
  for (int word = 0; word < SCREEN_WORDS; word++) {
    words.push_back(_alto.frameBuffer().word(word / FrameBuffer::SCANLINE_WORDS, word % FrameBuffer::SCANLINE_WORDS));
  }
  return words;
}

bool SieveRun::isWithin(const std::vector<unsigned short>& some, const std::vector<unsigned short>& others) {
  for (size_t word = 0; word < SCREEN_WORDS; word++) {
    if ((some[word] & ~others[word]) != 0) {
      return false;
    }
  }
  return true;
}

bool SieveRun::drawsWhatTheSieveHoldsInAFrame() {
  const std::vector<unsigned short> before = sieve();
  run(FRAME_CYCLES);
  const std::vector<unsigned short> after    = sieve();
  const bool                        wasClear = !isWithin(before, after);
  return wasClear || (isWithin(before, screen()) && isWithin(screen(), after));
}

std::vector<unsigned short> SieveRun::referenceSieve() {
  std::vector<bool> isComposite((size_t) NUMBERS, false);
  isComposite[1] = true;
  for (int factor = 2; factor < NUMBERS; factor++) {
    for (int multiple = 2 * factor; multiple < NUMBERS; multiple += factor) {
      isComposite[(size_t) multiple] = true;
    }
  }
  std::vector<unsigned short> words((size_t) SIEVE_WORDS, 0);
  for (int number = 1; number < NUMBERS; number += 2) {
    if (isComposite[(size_t) number]) {
      const int bit = number / 2;
      words[(size_t) (bit / Word16::BITS)] |= Word16::shiftRight(LEFTMOST_BIT, bit % Word16::BITS);
    }
  }
  return words;
}

int SieveRun::primesIn(const std::vector<unsigned short>& sieve) {
  const int two = 1;
  return std::accumulate(sieve.begin(), sieve.end(), two, [](int primes, unsigned short word) {
    return primes + Word16::BITS - (int) std::bitset<16>(word).count();
  });
}

#include "HyTypeTiming.hpp"

#include "hytype/DaisyWheel.hpp"
#include "timing/AltoTiming.hpp"

#include <algorithm>
#include <cstdlib>


static const long long NANOSECONDS_PER_MICRO = 1000;

HyTypeTiming::HyTypeTiming() :
  _petal(DaisyWheel::ZERO_PETAL),
  _wheelReady(0),
  _carriageReady(0),
  _paperReady(0),
  _motionReleased(0),
  _ribbonAdvanced(0),
  _lastStrike(0)
{
}

long long HyTypeTiming::cyclesIn(long long micros) {
  return AltoTiming::cyclesIn(micros * NANOSECONDS_PER_MICRO);
}

long long HyTypeTiming::wheelMicros(int petals) {
  return (petals == 0 ? 0 : WHEEL_START_MICROS + petals * PETAL_MICROS) + WHEEL_SETTLING_MICROS;
}

long long HyTypeTiming::carriageMicros(int displacement) {
  return (displacement == 0 ? 0 : CARRIAGE_START_MICROS + std::abs(displacement) * CARRIAGE_STEP_MICROS) + CARRIAGE_SETTLE_MICROS;
}

long long HyTypeTiming::paperMicros(int displacement) {
  return std::abs(displacement) * PAPER_STEP_MICROS + PAPER_SETTLING_MICROS;
}

void HyTypeTiming::rest() {
  _petal          = DaisyWheel::ZERO_PETAL;
  _wheelReady     = 0;
  _carriageReady  = 0;
  _paperReady     = 0;
  _motionReleased = 0;
  _ribbonAdvanced = 0;
  _lastStrike     = 0;
}

void HyTypeTiming::restore(long long cycle) {
  const long long restored = cycle + cyclesIn(RESTORE_MICROS);
  rest();
  _wheelReady    = restored;
  _carriageReady = restored;
  _paperReady    = restored;
}

void HyTypeTiming::moveCarriage(long long cycle, int displacement) {
  const long long start = std::max(cycle, std::max(_carriageReady, _motionReleased));
  _carriageReady = start + cyclesIn(carriageMicros(displacement));
}

void HyTypeTiming::feedPaper(long long cycle, int displacement) {
  const long long start = std::max(cycle, std::max(_paperReady, _motionReleased));
  _paperReady = start + cyclesIn(paperMicros(displacement));
}

void HyTypeTiming::strike(long long cycle, int character) {
  const int       petal   = DaisyWheel::petalOf(character);
  const long long settled = std::max(cycle, _wheelReady) + cyclesIn(wheelMicros(DaisyWheel::petalsBetween(_petal, petal)));
  _petal          = petal;
  _lastStrike     = std::max(std::max(settled, _ribbonAdvanced), std::max(_carriageReady, _paperReady));
  _motionReleased = _lastStrike + cyclesIn(MOTION_RELEASE_MICROS);
  _wheelReady     = _lastStrike + cyclesIn(WHEEL_RELEASE_MICROS);
  _ribbonAdvanced = _lastStrike + cyclesIn(RIBBON_ADVANCE_MICROS);
}

long long HyTypeTiming::lastStrike() const {
  return _lastStrike;
}

bool HyTypeTiming::isWheelReady(long long cycle) const {
  return cycle >= _wheelReady;
}

bool HyTypeTiming::isCarriageReady(long long cycle) const {
  return cycle >= _carriageReady;
}

bool HyTypeTiming::isPaperReady(long long cycle) const {
  return cycle >= _paperReady;
}

void HyTypeTiming::saveTo(SnapshotWriter* writer) const {
  writer->writeInt("petal", _petal);
  writer->writeLong("wheelReady", _wheelReady);
  writer->writeLong("carriageReady", _carriageReady);
  writer->writeLong("paperReady", _paperReady);
  writer->writeLong("motionReleased", _motionReleased);
  writer->writeLong("ribbonAdvanced", _ribbonAdvanced);
  writer->writeLong("lastStrike", _lastStrike);
}

void HyTypeTiming::restoreFrom(SnapshotReader* reader) {
  _petal          = reader->readInt("petal", _petal);
  _wheelReady     = reader->readLong("wheelReady", _wheelReady);
  _carriageReady  = reader->readLong("carriageReady", _carriageReady);
  _paperReady     = reader->readLong("paperReady", _paperReady);
  _motionReleased = reader->readLong("motionReleased", _motionReleased);
  _ribbonAdvanced = reader->readLong("ribbonAdvanced", _ribbonAdvanced);
  _lastStrike     = reader->readLong("lastStrike", _lastStrike);
}

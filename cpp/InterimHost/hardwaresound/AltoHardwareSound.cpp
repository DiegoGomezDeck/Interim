#include "AltoHardwareSound.hpp"

#include "SharedConversions.hpp"
#include "hardwaresound/SeekBurst.hpp"
#include "hardwaresound/SoundMath.hpp"
#include "hardwaresound/StrikeBurst.hpp"

#include <cmath>


static const double SILENCE = 0.00001;

AltoHardwareSound::AltoHardwareSound(const HardwareWaveforms* waveforms, int framesPerSecond) :
  _framesPerSecond(framesPerSecond),
  _schedule(framesPerSecond),
  _fans(waveforms->fans(), framesPerSecond),
  _disk(waveforms->disk(), framesPerSecond),
  _seeks({ -46, -35, -33, -33, -36, -41, -50 }, 2, framesPerSecond),
  _headLoads({ -46, -34, -30, -33, -28, -25, -29 }, 3, framesPerSecond),
  _strikes({ -33, -28, -23, -24, -25, -31, -45 }, 2000, framesPerSecond),
  _isPowered(false),
  _wasEverHeard(false),
  _disks(0),
  _disksLoudness(1),
  _lastRunningFrame(0),
  _nextStrikeFrame(0),
  _presence(0)
{
}

long long AltoHardwareSound::framesIn(double seconds) const {
  return SharedConversions::truncated(seconds * _framesPerSecond);
}

void AltoHardwareSound::writeNoise(long long cycle, HardwareNoise noise, int size) {
  forgetWhatNobodyHeard(cycle);
  const long long frame = _schedule.frameOf(cycle);
  switch (noise) {
    case HardwareNoise::RUNNING:
      running(size);
      break;
    case HardwareNoise::SWITCHED_OFF:
      switchOff();
      break;
    case HardwareNoise::SEEK:
      if (size > 0) {
        _seeks.add(new SeekBurst(size, frame, _framesPerSecond));
      }
      break;
    case HardwareNoise::STRIKE:
      strike(frame);
      break;
  }
}

void AltoHardwareSound::forgetWhatNobodyHeard(long long cycle) {
  if (_schedule.isTooFarAhead(cycle)) {
    _seeks.forgetAll();
    _strikes.forgetAll();
    _nextStrikeFrame = _schedule.frame();
  }
}

void AltoHardwareSound::running(int disks) {
  if (!_wasEverHeard) {
    _fans.startAtFullSpeed();
    if (disks > 0) {
      _disk.startAtFullSpeed();
    }
  }
  if (disks > 0) {
    _disksLoudness = std::sqrt((double) disks);
  }
  _wasEverHeard     = true;
  _isPowered        = true;
  _disks            = disks;
  _lastRunningFrame = _schedule.frame();
}

void AltoHardwareSound::switchOff() {
  _wasEverHeard = true;
  _isPowered    = false;
  _disks        = 0;
}

void AltoHardwareSound::strike(long long frame) {
  if (frame >= _nextStrikeFrame) {
    _strikes.add(new StrikeBurst(STRIKE_VOLUME, STRIKE_RING_SECONDS, frame, _framesPerSecond));
    _nextStrikeFrame = frame + framesIn(STRIKE_SECONDS);
  }
}

void AltoHardwareSound::loadHeads() {
  const long long frame = _schedule.frame();
  _headLoads.add(new StrikeBurst(LOAD_VOLUME - 4, LOAD_RING_SECONDS, frame, _framesPerSecond));
  _headLoads.add(new StrikeBurst(LOAD_VOLUME, LOAD_RING_SECONDS, frame + framesIn(0.09), _framesPerSecond));
  _headLoads.add(new StrikeBurst(LOAD_VOLUME - 6, LOAD_RING_SECONDS, frame + framesIn(0.342), _framesPerSecond));
}

bool AltoHardwareSound::isPresent() const {
  return !_isPowered || _schedule.frame() - _lastRunningFrame < framesIn(STOPPED_SECONDS);
}

double AltoHardwareSound::nextOfDisk() {
  const bool   wasAtFullSpeed = _disk.isAtFullSpeed();
  const double level          = _disk.next(_disks > 0) * _disksLoudness;
  if (!wasAtFullSpeed && _disk.isAtFullSpeed()) {
    loadHeads();
  }
  return level;
}

float AltoHardwareSound::nextLevel() {
  _schedule.advance();
  _presence += ((isPresent() ? 1 : 0) - _presence) / (FADE_SECONDS * _framesPerSecond);
  if (_presence < SILENCE) {
    return 0;
  }
  const long long frame = _schedule.frame();
  double          level = _seeks.next(frame) + _headLoads.next(frame) + _strikes.next(frame);
  if (_isPowered || !_fans.isStill()) {
    level += _fans.next(_isPowered);
  }
  if (_disks > 0 || !_disk.isStill()) {
    level += nextOfDisk();
  }
  return SharedConversions::toFloat(level * _presence * SoundMath::decibels(VOLUME));
}

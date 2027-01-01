#include "AltoHardwareSound.hpp"

#include "SharedConversions.hpp"
#include "hardwaresound/SeekBurst.hpp"
#include "hardwaresound/SoundMath.hpp"
#include "hardwaresound/StrikeBurst.hpp"
#include "timing/AltoTiming.hpp"

#include <cmath>


static const double SILENCE = 0.00001;

AltoHardwareSound::AltoHardwareSound(const HardwareWaveforms* waveforms, const AltoVoice& voice, int framesPerSecond) :
  _framesPerSecond(framesPerSecond),
  _schedule(framesPerSecond),
  _fans(waveforms->fans(), voice, framesPerSecond),
  _disk(waveforms->disk(), voice, framesPerSecond),
  _dover(voice, framesPerSecond),
  _seeks({ -46, -35, -33, -33, -36, -41, -50 }, 2, framesPerSecond),
  _headLoads({ -46, -34, -30, -33, -28, -25, -29 }, 3, framesPerSecond),
  _strikes({ -33, -28, -23, -24, -25, -31, -45 }, 2000, framesPerSecond),
  _knocks({ -35, -28.5, -26.5, -30.5, -28, -40, -62 }, 4000, framesPerSecond),
  _isPowered(false),
  _wasEverHeard(false),
  _disks(0),
  _disksLoudness(1),
  _lastRunningFrame(0),
  _lastPrintingFrame(-framesPerSecond),
  _nextStrikeFrame(0),
  _hearsFansAndMotors(true),
  _presence(0, PRESENCE_SECONDS, framesPerSecond),
  _fansLoudness(1, BACKGROUND_SECONDS, framesPerSecond),
  _motorsLoudness(1, BACKGROUND_SECONDS, framesPerSecond)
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
      seek(frame, DiabloModel::MODEL_31, size);
      break;
    case HardwareNoise::DIABLO_44_SEEK:
      seek(frame, DiabloModel::MODEL_44, size);
      break;
    case HardwareNoise::STRIKE:
      strike(frame);
      break;
    case HardwareNoise::PRINTING:
      _lastPrintingFrame = _schedule.frame();
      break;
    case HardwareNoise::SHEET:
      feedSheet(frame);
      break;
  }
}

void AltoHardwareSound::forgetWhatNobodyHeard(long long cycle) {
  if (_schedule.isTooFarAhead(cycle)) {
    _seeks.forgetAll();
    _strikes.forgetAll();
    _knocks.forgetAll();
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

void AltoHardwareSound::seek(long long frame, const DiabloModel& model, int tracks) {
  if (tracks > 0) {
    const double travelSeconds = SharedConversions::toDouble(model.seekNanoseconds(tracks)) / SharedConversions::toDouble(AltoTiming::NANOSECONDS_PER_SECOND);
    _seeks.add(new SeekBurst(tracks, travelSeconds, frame, _framesPerSecond));
  }
}

void AltoHardwareSound::strike(long long frame) {
  if (frame >= _nextStrikeFrame) {
    _strikes.add(new StrikeBurst(STRIKE_VOLUME, STRIKE_RING_SECONDS, frame, _framesPerSecond));
    _nextStrikeFrame = frame + framesIn(STRIKE_SECONDS);
  }
}

void AltoHardwareSound::feedSheet(long long frame) {
  _knocks.add(new StrikeBurst(KNOCK_VOLUME, KNOCK_RING_SECONDS, frame, _framesPerSecond));
  _knocks.add(new StrikeBurst(KNOCK_VOLUME, KNOCK_RING_SECONDS, frame + framesIn(KNOCK_SECONDS), _framesPerSecond));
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

bool AltoHardwareSound::isPrinting() const {
  return _schedule.frame() - _lastPrintingFrame < framesIn(STOPPED_SECONDS);
}

void AltoHardwareSound::hearFansAndMotors(bool areHeard) {
  _hearsFansAndMotors = areHeard;
}

bool AltoHardwareSound::areMotorsHeard() const {
  const bool justSpins = _disks > 0 && _disk.isAtFullSpeed();
  return _hearsFansAndMotors || !justSpins;
}

double AltoHardwareSound::nextOfFansAndDover() {
  double level = 0;
  if (_isPowered || !_fans.isStill()) {
    level += _fans.next(_isPowered);
  }
  if (isPrinting() || !_dover.isStill()) {
    level += _dover.next(isPrinting());
  }
  return level * _fansLoudness.next(_hearsFansAndMotors);
}

double AltoHardwareSound::nextOfDisk() {
  const bool   wasAtFullSpeed = _disk.isAtFullSpeed();
  const double level          = _disk.next(_disks > 0) * _disksLoudness * _motorsLoudness.next(areMotorsHeard());
  if (!wasAtFullSpeed && _disk.isAtFullSpeed()) {
    loadHeads();
  }
  return level;
}

float AltoHardwareSound::nextLevel() {
  _schedule.advance();
  const double presence = _presence.next(isPresent());
  if (presence < SILENCE) {
    return 0;
  }
  double background = nextOfFansAndDover();
  if (_disks > 0 || !_disk.isStill()) {
    background += nextOfDisk();
  }
  const long long frame = _schedule.frame();
  const double    level = _seeks.next(frame) + _headLoads.next(frame) + _strikes.next(frame) + _knocks.next(frame) + background * SoundMath::decibels(BACKGROUND);
  return SharedConversions::toFloat(level * presence * SoundMath::decibels(VOLUME));
}

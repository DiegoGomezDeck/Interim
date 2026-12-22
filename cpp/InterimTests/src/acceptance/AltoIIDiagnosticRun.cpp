#include "AltoIIDiagnosticRun.hpp"

#include "acceptance/AltoPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "disk/DiskUnit.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <iostream>


static const AltoIIXMSystem ALTO_II_XM;

AltoIIDiagnosticRun::AltoIIDiagnosticRun(const std::string& diskPath, long long cycles, const AltoBoards& boards) :
  _pack(diskPath),
  _proms(AltoPROMs::of(ALTO_II_XM)),
  _oneKRAM(),
  _alto(&_proms, &ALTO_II_XM, &_oneKRAM, AltoHardware::DEFAULT_HOST_ADDRESS, boards),
  _mouseHand(_alto.devices()->mouse()),
  _clock(),
  _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
  _schedules(),
  _cycle(0)
{
  _alto.loadPack(DiskUnit::DP0, &_pack);
}

void AltoIIDiagnosticRun::loadTridentPack(int drive, DiskPack* pack) {
  _alto.loadTridentPack(drive, pack);
}

void AltoIIDiagnosticRun::typeAt(long long cycle, const std::vector<AltoKey>& keys) {
  std::unique_ptr<KeySchedule> schedule(new KeySchedule(_alto.devices(), cycle, KEY_DOWN_CYCLES, KEY_UP_CYCLES));
  for (const AltoKey key : keys) {
    schedule->type(key);
  }
  _schedules.push_back(std::move(schedule));
}

void AltoIIDiagnosticRun::runUntil(long long cycle) {
  for (; _cycle < cycle; _cycle++) {
    playSchedules();
    _alto.machine()->cycle();
    _mouseHand.elapse(1);
    _progress.cycled();
  }
  playSchedules();
}

void AltoIIDiagnosticRun::moveMouse(int dx, int dy) {
  _mouseHand.move(dx, dy);
}

InputDevices& AltoIIDiagnosticRun::devices() {
  return *_alto.devices();
}

const FrameBuffer& AltoIIDiagnosticRun::frameBuffer() const {
  return _alto.frameBuffer();
}

const ControlRAM& AltoIIDiagnosticRun::controlRAM() {
  return _alto.machine()->processor().controlRAM();
}

std::string AltoIIDiagnosticRun::writeScreen(const std::string& file) const {
  const std::string png = InterimOutputs::path(file);
  FrameBufferPNGFile::write(png, _alto.frameBuffer());
  return png;
}

void AltoIIDiagnosticRun::playSchedules() {
  for (const std::unique_ptr<KeySchedule>& schedule : _schedules) {
    schedule->playUntil(_cycle);
  }
}

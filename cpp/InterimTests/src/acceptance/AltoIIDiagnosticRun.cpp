#include "AltoIIDiagnosticRun.hpp"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <iostream>


static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

AltoIIDiagnosticRun::AltoIIDiagnosticRun(const std::string& diskPath, long long cycles) :
  _proms(AltoIIPROMs::folder()),
  _rom(&_proms),
  _constants(&_proms),
  _dispatchPROMs(AltoIIPROMs::dispatchFolder()),
  _dispatch(&_dispatchPROMs, &ALTO_II_XM.dispatchPROMChip()),
  _pack(diskPath),
  _devices(),
  _mainMemory(&_devices),
  _alto(&_rom, &_constants, &_mainMemory, &ALTO_II_XM.systemType(), &ONE_K_RAM, &_dispatch, AltoHardware::DEFAULT_HOST_ADDRESS),
  _mouseHand(_devices.mouse()),
  _clock(),
  _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
  _schedules(),
  _cycle(0),
  _tridentConnected(false)
{
  _alto.loadPack(DiskUnit::DP0, &_pack);
  _alto.connectMouse(_devices.mouse());
}

void AltoIIDiagnosticRun::loadTridentPack(int drive, TridentPack* pack) {
  if (!_tridentConnected) {
    _alto.connectTrident();
    _tridentConnected = true;
  }
  _alto.loadTridentPack(drive, pack);
}

void AltoIIDiagnosticRun::typeAt(long long cycle, const std::vector<AltoKey>& keys) {
  std::unique_ptr<KeySchedule> schedule(new KeySchedule(&_devices, cycle, KEY_DOWN_CYCLES, KEY_UP_CYCLES));
  for (const AltoKey key : keys) {
    schedule->type(key);
  }
  _schedules.push_back(std::move(schedule));
}

void AltoIIDiagnosticRun::runUntil(long long cycle) {
  for (; _cycle < cycle; _cycle++) {
    playSchedules();
    _alto.cycle();
    _mouseHand.elapse(1);
    _progress.cycled();
  }
  playSchedules();
}

void AltoIIDiagnosticRun::moveMouse(int dx, int dy) {
  _mouseHand.move(dx, dy);
}

InputDevices& AltoIIDiagnosticRun::devices() {
  return _devices;
}

const FrameBuffer& AltoIIDiagnosticRun::frameBuffer() const {
  return _alto.frameBuffer();
}

const ControlRAM& AltoIIDiagnosticRun::controlRAM() const {
  return _alto.processor().controlRAM();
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

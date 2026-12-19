#include "AltoIIDiagnosticRun.hpp"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "system/AltoIIXMSystemType.hpp"

#include <iostream>


static const AltoIIXMSystemType   ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;

AltoIIDiagnosticRun::AltoIIDiagnosticRun(const std::string& disk, int cycles) :
  _proms(AltoIIPROMs::folder()),
  _rom(&_proms),
  _constants(&_proms),
  _dispatch(),
  _pack(AltoIIDisks::path(disk)),
  _devices(),
  _mainMemory(&_devices),
  _alto(&_rom, &_constants, &_mainMemory, &ALTO_II_XM, &ONE_K_RAM, AltoII::DEFAULT_HOST_ADDRESS),
  _clock(),
  _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
  _schedules(),
  _cycle(0)
{
  _alto.configureDispatchPROM(_dispatch.prom());
  _alto.loadPack(DiskUnit::DP0, &_pack);
  _alto.connectMouse(_devices.mouse());
}

void AltoIIDiagnosticRun::typeAt(int cycle, const std::vector<AltoKey>& keys) {
  std::unique_ptr<KeySchedule> schedule(new KeySchedule(&_devices, cycle, KEY_DOWN_CYCLES, KEY_UP_CYCLES));
  for (const AltoKey key : keys) {
    schedule->type(key);
  }
  _schedules.push_back(std::move(schedule));
}

void AltoIIDiagnosticRun::runUntil(int cycle) {
  for (; _cycle < cycle; _cycle++) {
    playSchedules();
    _alto.cycle();
    _progress.cycled();
  }
  playSchedules();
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

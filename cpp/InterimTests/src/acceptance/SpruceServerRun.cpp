#include "SpruceServerRun.hpp"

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
static const char* const          SPRUCE_SERVER_1 = "spruce-server-1.dsk";
static const char* const          SPRUCE_SERVER_2 = "spruce-server-2.dsk";

bool SpruceServerRun::present() {
  return AltoIIPROMs::present() && AltoIIDisks::goodDiabloPresent(SPRUCE_SERVER_1) && AltoIIDisks::goodDiabloPresent(SPRUCE_SERVER_2);
}

SpruceServerRun::SpruceServerRun(int cycles) :
  _proms(AltoIIPROMs::folder()),
  _rom(&_proms),
  _constants(&_proms),
  _dispatch(),
  _pack1(AltoIIDisks::goodDiabloPath(SPRUCE_SERVER_1)),
  _pack2(AltoIIDisks::goodDiabloPath(SPRUCE_SERVER_2)),
  _devices(),
  _mainMemory(&_devices),
  _alto(&_rom, &_constants, &_mainMemory, &ALTO_II_XM, &ONE_K_RAM, _dispatch.prom(), AltoHardware::DEFAULT_HOST_ADDRESS),
  _mouseHand(_devices.mouse()),
  _clock(),
  _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
  _schedules(),
  _cycle(0)
{
  _alto.loadPack(DiskUnit::DP0, &_pack1);
  _alto.loadPack(DiskUnit::DP1, &_pack2);
  _alto.connectMouse(_devices.mouse());
  _alto.connectOrbit();
}

void SpruceServerRun::connectPageSink(PageSink* pageSink) {
  _alto.connectPageSink(pageSink);
}

void SpruceServerRun::jumperROSCable() {
  _alto.jumperROSCable();
}

const CycleClock* SpruceServerRun::clock() const {
  return _alto.clock();
}

void SpruceServerRun::typeAt(int cycle, const std::vector<AltoKey>& keys) {
  std::unique_ptr<KeySchedule> schedule(new KeySchedule(&_devices, cycle, KEY_DOWN_CYCLES, KEY_UP_CYCLES));
  for (const AltoKey key : keys) {
    schedule->type(key);
  }
  _schedules.push_back(std::move(schedule));
}

void SpruceServerRun::runUntil(int cycle) {
  for (; _cycle < cycle; _cycle++) {
    playSchedules();
    _alto.cycle();
    _mouseHand.elapse(1);
    _progress.cycled();
  }
  playSchedules();
}

int SpruceServerRun::cycle() const {
  return _cycle;
}

void SpruceServerRun::moveMouse(int dx, int dy) {
  _mouseHand.move(dx, dy);
}

InputDevices& SpruceServerRun::devices() {
  return _devices;
}

const FrameBuffer& SpruceServerRun::frameBuffer() const {
  return _alto.frameBuffer();
}

std::string SpruceServerRun::writeScreen(const std::string& file) const {
  const std::string png = InterimOutputs::path(file);
  FrameBufferPNGFile::write(png, _alto.frameBuffer());
  return png;
}

void SpruceServerRun::playSchedules() {
  for (const std::unique_ptr<KeySchedule>& schedule : _schedules) {
    schedule->playUntil(_cycle);
  }
}

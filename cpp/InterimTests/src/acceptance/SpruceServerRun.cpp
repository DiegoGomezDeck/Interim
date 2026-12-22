#include "SpruceServerRun.hpp"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/DiskPackCopy.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/OrbitBoard.hpp"
#include "fakes/TridentBoard.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoIIXMSystem.hpp"

#include <iostream>


static const AltoIIXMSystem       ALTO_II_XM;
static const OneKRAMConfiguration ONE_K_RAM;
static const char* const          SPRUCE_SERVER_1 = "spruce-server-1.dsk";
static const char* const          SPRUCE_SERVER_2 = "spruce-server-2.dsk";

bool SpruceServerRun::present() {
  return AltoIIPROMs::present() && AltoIIDisks::goodDiabloPresent(SPRUCE_SERVER_1) && AltoIIDisks::goodDiabloPresent(SPRUCE_SERVER_2);
}

SpruceServerRun::SpruceServerRun(int cycles) :
  _proms(AltoIIPROMs::dispatchFolder(), ALTO_II_XM.promFolder()),
  _pack1(AltoIIDisks::goodDiabloPath(SPRUCE_SERVER_1)),
  _pack2(AltoIIDisks::goodDiabloPath(SPRUCE_SERVER_2)),
  _alto(&_proms, &ALTO_II_XM, &ONE_K_RAM, AltoHardware::DEFAULT_HOST_ADDRESS, TridentBoard::NONE, OrbitBoard::CONNECTED),
  _mouseHand(_alto.devices()->mouse()),
  _clock(),
  _progress(std::cout, _clock, cycles, CycleProgress::TEN_MILLION),
  _schedules(),
  _cycle(0)
{
  _alto.loadPack(DiskUnit::DP0, &_pack1);
  _alto.loadPack(DiskUnit::DP1, &_pack2);
}

void SpruceServerRun::connectPageSink(PageSink* pageSink) {
  _alto.connectPageSink(pageSink);
}

void SpruceServerRun::jumperROSCable() {
  _alto.machine()->jumperROSCable();
}

const CycleClock* SpruceServerRun::clock() {
  return _alto.machine()->clock();
}

void SpruceServerRun::typeAt(int cycle, const std::vector<AltoKey>& keys) {
  std::unique_ptr<KeySchedule> schedule(new KeySchedule(_alto.devices(), cycle, KEY_DOWN_CYCLES, KEY_UP_CYCLES));
  for (const AltoKey key : keys) {
    schedule->type(key);
  }
  _schedules.push_back(std::move(schedule));
}

void SpruceServerRun::runUntil(int cycle) {
  for (; _cycle < cycle; _cycle++) {
    playSchedules();
    _alto.machine()->cycle();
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
  return *_alto.devices();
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

void SpruceServerRun::copyPacksTo(SpruceServerRun* run) const {
  DiskPackCopy::copy(_pack1, &run->_pack1);
  DiskPackCopy::copy(_pack2, &run->_pack2);
}

void SpruceServerRun::saveTo(SnapshotWriter* writer) const {
  _alto.saveTo(writer);
  writer->writeInt("cycle", _cycle);
}

void SpruceServerRun::restoreFrom(SnapshotReader* reader) {
  _alto.restoreFrom(reader);
  _cycle = reader->readInt("cycle", _cycle);
}

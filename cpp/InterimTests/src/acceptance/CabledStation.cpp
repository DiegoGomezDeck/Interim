#include "CabledStation.hpp"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/InterimResources.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/TridentBoard.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"


CabledStation::CabledStation(const Run& run) :
  _host(),
  _proms(AltoIIPROMs::dispatchFolder(), SystemName::named(run.systemName()).promFolder()),
  _pack(InterimResources::folder() + "/restricted/" + run.drive0()),
  _session(&_proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), TridentBoard::NONE, &_host)
{
  _session.loadPack(DiskUnit::DP0, &_pack);
}

InterimSession* CabledStation::session() {
  return &_session;
}

void CabledStation::type(const std::string& text) {
  _session.input()->paste(text);
}

const DiskPackFile& CabledStation::pack() const {
  return _pack;
}

const FrameBuffer& CabledStation::frameBuffer() {
  return _session.machine()->frameBuffer();
}

std::string CabledStation::writeScreen(const std::string& file) {
  const std::string png = InterimOutputs::path(file);
  FrameBufferPNGFile::write(png, frameBuffer());
  return png;
}

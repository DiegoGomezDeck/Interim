#include "CabledStation.hpp"

#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/InterimResources.hpp"
#include "disk/DiskUnit.hpp"
#include "fakes/TridentBoard.hpp"
#include "input/MouseLocation.hpp"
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

void CabledStation::moveMouseTo(int x, int y) {
  const MouseLocation mouse(&_session.machine()->mainMemory());
  _session.input()->mouseMoved(x - mouse.x(), y - mouse.y());
}

void CabledStation::press(MouseButton button) {
  _session.input()->pacer()->mouseButtonDown(button);
}

void CabledStation::release(MouseButton button) {
  _session.input()->pacer()->mouseButtonUp(button);
}

void CabledStation::click(MouseButton button) {
  press(button);
  release(button);
}

const DiskPackFile& CabledStation::pack() const {
  return _pack;
}

const FrameBuffer& CabledStation::frameBuffer() {
  return _session.machine()->frameBuffer();
}

std::string CabledStation::ink(const ScreenArea& area) {
  const FrameBuffer& screen = frameBuffer();
  std::string        ink;
  for (int y = area.top; y < area.top + area.height; y++) {
    for (int x = area.left; x < area.left + area.width; x++) {
      ink += screen.isBlack(x, y) ? '#' : '.';
    }
  }
  return ink;
}

std::string CabledStation::writeScreen(const std::string& file) {
  const std::string png = InterimOutputs::path(file);
  FrameBufferPNGFile::write(png, frameBuffer());
  return png;
}

#include "CabledStation.hpp"

#include "acceptance/AltoPROMs.hpp"
#include "acceptance/InterimOutputs.hpp"
#include "acceptance/InterimResources.hpp"
#include "disk/DiskUnit.hpp"
#include "input/MouseLocation.hpp"
#include "platform/FrameBufferPNGFile.hpp"
#include "session/SystemName.hpp"


CabledStation::CabledStation(const Run& run) :
  _host(),
  _proms(AltoPROMs::of(SystemName::named(run.systemName()))),
  _session(run, &_proms, InterimResources::folder() + "/restricted/", &_host)
{
}

CabledStation::CabledStation(const Run& run, const MachineSnapshot& snapshot) :
  _host(),
  _proms(AltoPROMs::of(SystemName::named(run.systemName()))),
  _session(run, &_proms, snapshot, &_host)
{
}

InterimSession* CabledStation::session() {
  return _session.session();
}

void CabledStation::type(const std::string& text) {
  session()->input()->paste(text);
}

void CabledStation::moveMouseTo(const ScreenPoint& point) {
  const MouseLocation mouse(&session()->machine()->mainMemory());
  session()->input()->mouseMoved(point.x - mouse.x(), point.y - mouse.y());
}

void CabledStation::press(MouseButton button) {
  session()->input()->pacer()->mouseButtonDown(button);
}

void CabledStation::release(MouseButton button) {
  session()->input()->pacer()->mouseButtonUp(button);
}

void CabledStation::click(MouseButton button) {
  press(button);
  release(button);
}

const DiskPackFile& CabledStation::pack() const {
  return *_session.pack(DiskUnit::DP0);
}

MachineSnapshot CabledStation::snapshot() const {
  return _session.snapshot();
}

const FrameBuffer& CabledStation::frameBuffer() {
  return session()->machine()->frameBuffer();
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

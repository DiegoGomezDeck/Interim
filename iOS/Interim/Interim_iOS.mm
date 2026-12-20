#import "Interim_iOS.hpp"

#import "AltoScreenView.h"
#import "InfoView.h"

#import <QuartzCore/QuartzCore.h>

#include "activity/ActivityText.hpp"
#include "panels/InfoLine.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"

#include <vector>


static const double MILLIS_PER_SECOND = 1000;
static const int    ANY_FREE_PORT     = 0;

Interim_iOS::Interim_iOS(const std::string& promFolder, const Run& run, const std::string& restricted) :
  _proms(promFolder),
  _pack0(packAt(run.drive0In(restricted))),
  _pack1(packAt(run.drive1In(restricted))),
  _tridentPacks(run.tridentsIn(restricted)),
  _peerCable(peerCableFor(run)),
  _bonjourPeers(bonjourPeersOf(_peerCable.get())),
  _audioOutput(),
  _session(&_proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), this),
  _screenView([[AltoScreenView alloc] initWithScreen:_session.screen()]),
  _infoView([[InfoView alloc] initWithRun:run]),
  _panelInfoView([[InfoView alloc] initWithRun:run]),
  _input(_session.input())
{
  load(DiskUnit::DP0, _pack0.get());
  load(DiskUnit::DP1, _pack1.get());
  if (run.hasTridentBoard()) {
    connectTrident();
  }
  _session.connectAudioSink(_audioOutput.sink());
  if (_peerCable != nullptr) {
    _session.plugIntoCable(_peerCable.get());
  }
}

std::unique_ptr<DiskPackFile> Interim_iOS::packAt(const std::string& path) {
  return path.empty() ? nullptr : std::make_unique<DiskPackFile>(path);
}

std::unique_ptr<PeerCable> Interim_iOS::peerCableFor(const Run& run) {
  return run.isOnUDPCable() ? std::make_unique<PeerCable>(ANY_FREE_PORT) : nullptr;
}

std::unique_ptr<BonjourPeers_iOS> Interim_iOS::bonjourPeersOf(PeerCable* cable) {
  return cable != nullptr ? std::make_unique<BonjourPeers_iOS>(cable) : nullptr;
}

void Interim_iOS::load(DiskUnit unit, DiskPackFile* pack) {
  if (pack != nullptr) {
    _session.loadPack(unit, pack);
  }
}

void Interim_iOS::connectTrident() {
  _session.connectTrident();
  for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
    if (_tridentPacks.pack(drive) != nullptr) {
      _session.loadTridentPack(drive, _tridentPacks.pack(drive));
    }
  }
}

void Interim_iOS::step() {
  if (_input.hasMotion()) {
    _session.pointer()->yieldMouse();
  }
  _input.handOverMotion();
  _session.step();
}

AltoScreenView* Interim_iOS::screenView() const {
  return _screenView;
}

InfoView* Interim_iOS::infoView() const {
  return _infoView;
}

InfoView* Interim_iOS::panelInfoView() const {
  return _panelInfoView;
}

InputDevices_iOS* Interim_iOS::input() {
  return &_input;
}

HostPointer* Interim_iOS::pointer() {
  return _session.pointer();
}

const AltoScreen* Interim_iOS::screen() const {
  return _session.screen();
}

const PeerCable* Interim_iOS::peerCable() const {
  return _peerCable.get();
}

long long Interim_iOS::cycles() const {
  return _session.cycles();
}

double Interim_iOS::nowMillis() {
  return CACurrentMediaTime() * MILLIS_PER_SECOND;
}

void Interim_iOS::showFrame() {
  [_screenView showFrame];
}

void Interim_iOS::showSpeed(const Speed& speed) {
  [_infoView showSpeed:speed];
  [_panelInfoView showSpeed:speed];
}

void Interim_iOS::showActivity(const AltoHardwareActivity& activity, bool halted) {
  const std::vector<InfoLine> lines = ActivityText::of(activity, halted);
  [_infoView showActivity:lines];
  [_panelInfoView showActivity:lines];
}

void Interim_iOS::showHalt(const std::string& reason, long long cycles) {
  NSLog(@"The Alto halted at cycle %lld: %s", cycles, reason.c_str());
  [_infoView showHalt:reason atCycle:cycles];
  [_panelInfoView showHalt:reason atCycle:cycles];
}

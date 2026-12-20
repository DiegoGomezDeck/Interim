#import "InterimMachine_iOS.hpp"

#import "AltoScreenView.h"
#import "InfoView.h"

#include "activity/ActivityText.hpp"
#include "panels/InfoLine.hpp"
#include "session/ControlRAMSize.hpp"
#include "session/SystemName.hpp"

#include <vector>


static const int ANY_FREE_PORT = 0;

InterimMachine_iOS::InterimMachine_iOS(const std::string& promFolder, const Run& run, const std::string& restricted, HostClock* clock) :
  _clock(clock),
  _proms(promFolder),
  _pack0(packAt(run.drive0In(restricted))),
  _pack1(packAt(run.drive1In(restricted))),
  _tridentPacks(run.tridentsIn(restricted)),
  _peerCable(peerCableFor(run, &_peerCableLog)),
  _bonjourPeers(bonjourPeersOf(_peerCable.get())),
  _session(&_proms, &SystemName::named(run.systemName()), &ControlRAMSize::named(run.controlRAM()), run.hostAddress(), this),
  _screenView([[AltoScreenView alloc] initWithScreen:_session.screen()]),
  _panelInfoView([[InfoView alloc] initWithRun:run])
{
  load(DiskUnit::DP0, _pack0.get());
  load(DiskUnit::DP1, _pack1.get());
  if (run.hasTridentBoard()) {
    connectTrident();
  }
  if (_peerCable != nullptr) {
    _session.plugIntoCable(_peerCable.get());
  }
}

std::unique_ptr<DiskPackFile> InterimMachine_iOS::packAt(const std::string& path) {
  return path.empty() ? nullptr : std::make_unique<DiskPackFile>(path);
}

std::unique_ptr<PeerCable> InterimMachine_iOS::peerCableFor(const Run& run, PeerCableObserver* observer) {
  if (!run.isOnUDPCable()) {
    return nullptr;
  }
  std::unique_ptr<PeerCable> cable = std::make_unique<PeerCable>(ANY_FREE_PORT);
  cable->registerObserver(observer);
  return cable;
}

std::unique_ptr<BonjourPeers_iOS> InterimMachine_iOS::bonjourPeersOf(PeerCable* cable) {
  return cable != nullptr ? std::make_unique<BonjourPeers_iOS>(cable) : nullptr;
}

void InterimMachine_iOS::load(DiskUnit unit, DiskPackFile* pack) {
  if (pack != nullptr) {
    _session.loadPack(unit, pack);
  }
}

void InterimMachine_iOS::connectTrident() {
  _session.connectTrident();
  for (int drive = 0; drive < _tridentPacks.drives(); drive++) {
    if (_tridentPacks.pack(drive) != nullptr) {
      _session.loadTridentPack(drive, _tridentPacks.pack(drive));
    }
  }
}

void InterimMachine_iOS::step() {
  _session.step();
}

AltoScreenView* InterimMachine_iOS::screenView() const {
  return _screenView;
}

InfoView* InterimMachine_iOS::panelInfoView() const {
  return _panelInfoView;
}

HostPointer* InterimMachine_iOS::pointer() {
  return _session.pointer();
}

const AltoScreen* InterimMachine_iOS::screen() const {
  return _session.screen();
}

const PeerCable* InterimMachine_iOS::peerCable() const {
  return _peerCable.get();
}

long long InterimMachine_iOS::cycles() const {
  return _session.cycles();
}

PacedInput* InterimMachine_iOS::input() {
  return _session.input();
}

void InterimMachine_iOS::connectAudioSink(AudioSink* sink) {
  _session.connectAudioSink(sink);
}

double InterimMachine_iOS::nowMillis() {
  return _clock->nowMillis();
}

void InterimMachine_iOS::showFrame() {
  [_screenView showFrame];
}

void InterimMachine_iOS::showSpeed(const Speed& speed) {
  [_panelInfoView showSpeed:speed];
}

void InterimMachine_iOS::showActivity(const AltoHardwareActivity& activity, bool halted) {
  const std::vector<InfoLine> lines = ActivityText::of(activity, halted);
  [_panelInfoView showActivity:lines];
}

void InterimMachine_iOS::showHalt(const std::string& reason, long long cycles) {
  NSLog(@"The Alto halted at cycle %lld: %s", cycles, reason.c_str());
  [_panelInfoView showHalt:reason atCycle:cycles];
}

void InterimMachine_iOS::pagePrinted(const PrintTray& tray) {
}

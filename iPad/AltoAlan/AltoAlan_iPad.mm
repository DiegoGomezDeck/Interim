#import "AltoAlan_iPad.hpp"

#import "AltoScreenView.h"
#import "InfoView.h"

#import <QuartzCore/QuartzCore.h>


static const double MILLIS_PER_SECOND = 1000;

AltoAlan_iPad::AltoAlan_iPad(const std::string& promFolder, const Run& run, const std::string& restricted) :
  _proms(promFolder),
  _pack0(packAt(run.drive0In(restricted))),
  _pack1(packAt(run.drive1In(restricted))),
  _session(&_proms, &run.system(), &run.controlMemory(), this),
  _screenView([[AltoScreenView alloc] initWithScreen:_session.screen()]),
  _infoView([[InfoView alloc] initWithRun:run]),
  _panelInfoView([[InfoView alloc] initWithRun:run]),
  _input(_session.input())
{
  load(DiskUnit::DP0, _pack0.get());
  load(DiskUnit::DP1, _pack1.get());
}

std::unique_ptr<DiskPackFile> AltoAlan_iPad::packAt(const std::string& path) {
  return path.empty() ? nullptr : std::make_unique<DiskPackFile>(path);
}

void AltoAlan_iPad::load(DiskUnit unit, DiskPackFile* pack) {
  if (pack != nullptr) {
    _session.loadPack(unit, pack);
  }
}

void AltoAlan_iPad::step() {
  if (_input.hasMotion()) {
    _session.pointer()->yieldMouse();
  }
  _input.handOverMotion();
  _session.step();
}

AltoScreenView* AltoAlan_iPad::screenView() const {
  return _screenView;
}

InfoView* AltoAlan_iPad::infoView() const {
  return _infoView;
}

InfoView* AltoAlan_iPad::panelInfoView() const {
  return _panelInfoView;
}

InputDevices_iPad* AltoAlan_iPad::input() {
  return &_input;
}

HostPointer* AltoAlan_iPad::pointer() {
  return _session.pointer();
}

const AltoScreen* AltoAlan_iPad::screen() const {
  return _session.screen();
}

long long AltoAlan_iPad::cycles() const {
  return _session.cycles();
}

double AltoAlan_iPad::nowMillis() {
  return CACurrentMediaTime() * MILLIS_PER_SECOND;
}

void AltoAlan_iPad::showFrame() {
  [_screenView showFrame];
}

void AltoAlan_iPad::showSpeed(const Speed& speed) {
  [_infoView showSpeed:speed];
  [_panelInfoView showSpeed:speed];
}

void AltoAlan_iPad::showActivity(const AltoIIActivity& activity, bool halted) {
}

void AltoAlan_iPad::showHalt(const std::string& reason, long long cycles) {
  NSLog(@"The Alto halted at cycle %lld: %s", cycles, reason.c_str());
  [_infoView showHalt:reason atCycle:cycles];
  [_panelInfoView showHalt:reason atCycle:cycles];
}

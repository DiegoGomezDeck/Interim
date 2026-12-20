#import "Interim_iOS.hpp"

#import "AltoScreenView.h"
#import "InfoView.h"

#import <QuartzCore/QuartzCore.h>

#include "ActivityText.hpp"
#include "InfoLine.hpp"

#include <vector>


static const double MILLIS_PER_SECOND = 1000;

Interim_iOS::Interim_iOS(const std::string& promFolder, const Run& run, const std::string& restricted) :
  _proms(promFolder),
  _pack0(packAt(run.drive0In(restricted))),
  _pack1(packAt(run.drive1In(restricted))),
  _audioOutput(),
  _session(&_proms, &run.system(), &run.controlMemory(), AltoII::DEFAULT_HOST_ADDRESS, this),
  _screenView([[AltoScreenView alloc] initWithScreen:_session.screen()]),
  _infoView([[InfoView alloc] initWithRun:run]),
  _panelInfoView([[InfoView alloc] initWithRun:run]),
  _input(_session.input())
{
  load(DiskUnit::DP0, _pack0.get());
  load(DiskUnit::DP1, _pack1.get());
  _session.connectAudioSink(_audioOutput.sink());
}

std::unique_ptr<DiskPackFile> Interim_iOS::packAt(const std::string& path) {
  return path.empty() ? nullptr : std::make_unique<DiskPackFile>(path);
}

void Interim_iOS::load(DiskUnit unit, DiskPackFile* pack) {
  if (pack != nullptr) {
    _session.loadPack(unit, pack);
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

void Interim_iOS::showActivity(const AltoIIActivity& activity, bool halted) {
  const std::vector<InfoLine> lines = ActivityText::of(activity, halted);
  [_infoView showActivity:lines];
  [_panelInfoView showActivity:lines];
}

void Interim_iOS::showHalt(const std::string& reason, long long cycles) {
  NSLog(@"The Alto halted at cycle %lld: %s", cycles, reason.c_str());
  [_infoView showHalt:reason atCycle:cycles];
  [_panelInfoView showHalt:reason atCycle:cycles];
}

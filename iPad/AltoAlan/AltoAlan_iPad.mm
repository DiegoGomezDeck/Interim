#import "AltoAlan_iPad.hpp"

#import "AltoScreenView.h"

#import <QuartzCore/QuartzCore.h>

#include "AltoIIXMSystem.hpp"
#include "disk/DiskUnit.hpp"


static const double         MILLIS_PER_SECOND = 1000;
static const AltoIIXMSystem ALTO_II_XM;

AltoAlan_iPad::AltoAlan_iPad(const std::string& promFolder, const std::string& diskPath) :
  _proms(promFolder),
  _controlMemory(),
  _pack(diskPath),
  _session(&_proms, &ALTO_II_XM, &_controlMemory, this),
  _screenView([[AltoScreenView alloc] initWithScreen:_session.screen()]),
  _input(_session.input())
{
  _session.loadPack(DiskUnit::DP0, &_pack);
}

void AltoAlan_iPad::step() {
  _input.handOverMotion();
  _session.step();
}

AltoScreenView* AltoAlan_iPad::screenView() const {
  return _screenView;
}

InputDevices_iPad* AltoAlan_iPad::input() {
  return &_input;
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
}

void AltoAlan_iPad::showActivity(const AltoIIActivity& activity, bool halted) {
}

void AltoAlan_iPad::showHalt(const std::string& reason, long long cycles) {
  NSLog(@"The Alto halted at cycle %lld: %s", cycles, reason.c_str());
}

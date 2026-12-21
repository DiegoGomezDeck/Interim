#import "Interim_iOS.hpp"

#import <QuartzCore/QuartzCore.h>


static const double MILLIS_PER_SECOND = 1000;

Interim_iOS::Interim_iOS(const std::string& promFolder, const Run& run, const std::string& restricted) :
  _audioOutput(),
  _machine(promFolder, run, restricted, this),
  _input(_machine.input())
{
  _machine.connectAudioSink(_audioOutput.sink());
}

void Interim_iOS::step() {
  if (_input.hasMotion()) {
    _machine.pointer()->yieldMouse();
  }
  _input.handOverMotion();
  _machine.step();
}

InterimMachine_iOS* Interim_iOS::shownMachine() {
  return &_machine;
}

AltoScreenView* Interim_iOS::screenView() const {
  return _machine.screenView();
}

InfoView* Interim_iOS::panelInfoView() const {
  return _machine.panelInfoView();
}

InputDevices_iOS* Interim_iOS::input() {
  return &_input;
}

HostPointer* Interim_iOS::pointer() {
  return _machine.pointer();
}

const AltoScreen* Interim_iOS::screen() const {
  return _machine.screen();
}

const PeerCable* Interim_iOS::peerCable() const {
  return _machine.peerCable();
}

long long Interim_iOS::cycles() const {
  return _machine.cycles();
}

double Interim_iOS::nowMillis() {
  return CACurrentMediaTime() * MILLIS_PER_SECOND;
}

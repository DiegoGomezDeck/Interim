#include "PoweredAlto.hpp"


static const double ONE_SECOND_MILLIS = 1000;

PoweredAlto::PoweredAlto(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, const AltoBoards& boards) :
  _alto(proms, system, controlMemory, hostAddress, boards),
  _mouseLocation(_alto.mainMemory()),
  _screen(&_alto.frameBuffer()),
  _activity(_alto.machine()),
  _loudspeaker(),
  _pacer(),
  _mouseFollower(&_mouseLocation, _alto.input()),
  _pointer(&_mouseLocation, &_mouseFollower, _screen.width(), _screen.height()),
  _speedMeter(ONE_SECOND_MILLIS)
{
}

Alto* PoweredAlto::alto() {
  return &_alto;
}

const Alto* PoweredAlto::alto() const {
  return &_alto;
}

const FrameBufferScreen* PoweredAlto::screen() const {
  return &_screen;
}

AltoHardwareActivity* PoweredAlto::activity() {
  return &_activity;
}

RealTimePacer* PoweredAlto::pacer() {
  return &_pacer;
}

MouseFollower* PoweredAlto::mouseFollower() {
  return &_mouseFollower;
}

HostPointer* PoweredAlto::pointer() {
  return &_pointer;
}

SpeedMeter* PoweredAlto::speedMeter() {
  return &_speedMeter;
}

void PoweredAlto::loadPack(DiskUnit unit, DiskPack* pack) {
  _alto.loadPack(unit, _activity.counting(unit, pack));
}

void PoweredAlto::loadTridentPack(int drive, DiskPack* pack) {
  _alto.loadTridentPack(drive, _activity.countingTrident(drive, pack));
}

void PoweredAlto::connectAudioDAC(AudioSink* sink) {
  _alto.connectAudioSink(_activity.counting(sink));
}

void PoweredAlto::connectLoudspeaker(AudioSink* sink) {
  _loudspeaker.connect(sink);
}

void PoweredAlto::plugLoudspeaker() {
  _alto.plugIntoUtilityPort(&_loudspeaker);
}

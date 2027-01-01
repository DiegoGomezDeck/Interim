#import "Interim_iOS.hpp"

#import "DeviceConditionsText_iOS.hpp"
#import "AltoScreenView.h"
#import "InfoView.h"

#include "log/LogText.hpp"
#include "panels/InfoText.hpp"
#include "room/HostTurns.hpp"
#include "room/LaneThreads.hpp"

#import <QuartzCore/QuartzCore.h>

#include <mutex>


static const double MILLIS_PER_SECOND = 1000;

Interim_iOS::Interim_iOS(const InstalledPROMs& proms, const Room& room, const RoomStart& start, RoomThreads threads, id<SoundEngine> soundEngine, LogSink* sink) :
  Interim_iOS(proms, room, start, threads, RoomOpening::AT_ONCE, soundEngine, sink)
{
}

Interim_iOS::Interim_iOS(const InstalledPROMs& proms, const Room& room, const RoomStart& start, RoomThreads threads, RoomOpening opening, id<SoundEngine> soundEngine, LogSink* sink) :
  _clock(this),
  _audioOutput(room.size(), soundEngine, NSNotificationCenter.defaultCenter),
  _timers(),
  _runner(runnerOf(room, threads, &_timers)),
  _log(room, &_clock, sink),
  _deviceConditions(^(NSProcessInfoThermalState thermalState, bool lowPowerMode) {
    sink->write(LogText::of(DeviceConditionsText_iOS::of(thermalState, lowPowerMode)));
  }),
  _lock(_runner->lock(), this, &_log),
  _machines(machinesOf(proms, room, start, &_clock, &_lock, &_log, sink, &_audioOutput)),
  _panelInfoView([[InfoView alloc] initWithLines:InfoText::of(room)]),
  _room(room, runningMachines(), clockFor(opening), &_lock, _runner.get()),
  _snapshots(room, &_lock, _runner.get(), runSessions())
{
  _room.followFocus(_audioOutput.speakers());
  _room.followFocus(_audioOutput.hardwareSound());
}

std::unique_ptr<RoomRunner> Interim_iOS::runnerOf(const Room& room, RoomThreads threads, FrameTimers* timers) {
  if (threads == RoomThreads::LANES && room.size() > 1) {
    return std::make_unique<LaneThreads>(room.lanes(), timers);
  }
  return std::make_unique<HostTurns>(room.lanes());
}

std::vector<std::unique_ptr<InterimMachine_iOS>> Interim_iOS::machinesOf(const InstalledPROMs& proms, const Room& room, const RoomStart& start, MillisClock* clock, RoomLock* lock, RoomLog* log, LogSink* sink, AudioOutput_iOS* audioOutput) {
  std::vector<std::unique_ptr<InterimMachine_iOS>> machines;
  for (int machine = 0; machine < room.size(); machine++) {
    const double startMillis = clock->nowMillis();
    machines.push_back(std::make_unique<InterimMachine_iOS>(proms, room, machine, start, clock, lock, log, sink));
    machines.back()->session()->connectAudioSink(audioOutput->speakers()->speakerOf(machine));
    machines.back()->session()->connectNoises(audioOutput->hardwareSound()->noisesOf(machine));
    log->ready(machine, clock->nowMillis() - startMillis);
  }
  return machines;
}

std::vector<RunningMachine*> Interim_iOS::runningMachines() const {
  std::vector<RunningMachine*> running;
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    running.push_back(machine.get());
  }
  return running;
}

RunSessions Interim_iOS::runSessions() const {
  std::vector<RunSession*> sessions;
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    sessions.push_back(machine->runSession());
  }
  return RunSessions(sessions);
}

RoomClock* Interim_iOS::clockFor(RoomOpening opening) {
  if (opening == RoomOpening::WAITING) {
    _clock.pause();
  }
  return &_clock;
}

void Interim_iOS::begin() {
  const std::lock_guard<RoomLock> locked(_lock);
  _clock.resume();
}

void Interim_iOS::showScreens() const {
  for (const std::unique_ptr<InterimMachine_iOS>& machine : _machines) {
    if (!machine->isOff()) {
      [machine->screenView() showFrame];
    }
  }
}

void Interim_iOS::step() {
  _room.step();
}

void Interim_iOS::switchOff() {
  _room.switchOff();
}

void Interim_iOS::pause() {
  _room.pause();
}

void Interim_iOS::resume() {
  _room.resume();
}

bool Interim_iOS::isPaused() const {
  return _room.isPaused();
}

void Interim_iOS::powerOff(int machine) {
  _room.powerOff(machine);
}

void Interim_iOS::powerOn(int machine) {
  _room.powerOn(machine);
}

void Interim_iOS::startAgain(int machine) {
  _room.startAgain(machine);
}

void Interim_iOS::changePack(int machine, DiskUnit unit, const std::string& path) {
  {
    const std::lock_guard<RoomLock> locked(_lock);
    _machines.at((size_t) machine)->runSession()->changePack(unit, path);
  }
  _room.showPack(machine, unit, path);
}

std::vector<unsigned char> Interim_iOS::packImage(int machine, DiskUnit unit) {
  const std::lock_guard<RoomLock> locked(_lock);
  return _machines.at((size_t) machine)->runSession()->pack(unit)->bytes();
}

void Interim_iOS::switchHardwareSoundTo(bool on) {
  _audioOutput.hardwareSound()->switchTo(on);
}

void Interim_iOS::switchFansAndMotorsTo(bool on) {
  _audioOutput.hardwareSound()->switchFansAndMotorsTo(on);
}

RoomSnapshot Interim_iOS::snapshot() {
  return _snapshots.take();
}

int Interim_iOS::size() const {
  return (int) _machines.size();
}

InterimMachine_iOS* Interim_iOS::machine(int index) const {
  return _machines.at((size_t) index).get();
}

RoomStage* Interim_iOS::stage() {
  return _room.stage();
}

InterimMachine_iOS* Interim_iOS::shownMachine() const {
  return machine(_room.shownMachine());
}

std::vector<RunCommand> Interim_iOS::offeredCommands() const {
  return _room.offeredCommands();
}

AltoScreenView* Interim_iOS::screenView() const {
  return shownMachine()->screenView();
}

InfoView* Interim_iOS::panelInfoView() const {
  return _panelInfoView;
}

RoomInput* Interim_iOS::input() {
  return _room.input();
}

Pointer* Interim_iOS::pointer() {
  return _room.pointer();
}

const AltoScreen* Interim_iOS::screen() const {
  return shownMachine()->screen();
}

const PeerCable* Interim_iOS::peerCable() const {
  return shownMachine()->peerCable();
}

long long Interim_iOS::cycles() const {
  return shownMachine()->cycles();
}

double Interim_iOS::nowMillis() {
  return CACurrentMediaTime() * MILLIS_PER_SECOND;
}

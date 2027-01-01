#include "InterimSession.hpp"

#include "SharedConversions.hpp"


static const std::string OFF    = "off";
static const std::string HYTYPE = "HyType";

InterimSession::InterimSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, const AltoBoards& boards, InterimSessionHost* host) :
  _proms(proms),
  _system(system),
  _controlMemory(controlMemory),
  _hostAddress(hostAddress),
  _boards(boards),
  _powered(coldAlto()),
  _screen(_powered->screen()),
  _bootKeys(),
  _packs(),
  _tridentPacks(),
  _noAudioSink(),
  _audioSink(&_noAudioSink),
  _hasAudioDAC(false),
  _hasLoudspeaker(false),
  _noNoises(),
  _noises(&_noNoises),
  _seekNoises(&_noNoises),
  _sheetNoises(&_noNoises),
  _hyTypePrinter(nullptr),
  _noTyping(),
  _noCable(),
  _silence(),
  _cable(&_noCable),
  _transceiver(nullptr),
  _printTray(host),
  _printedPages(),
  _host(host),
  _isOff(false),
  _haltedAtFrameStart(false),
  _frameStartMillis(0)
{
  connect(_powered);
}

InterimSession::~InterimSession() {
  delete _transceiver;
  delete _hyTypePrinter;
  delete _powered;
}

PoweredAlto* InterimSession::coldAlto() const {
  return new PoweredAlto(_proms, _system, _controlMemory, _hostAddress, _boards);
}

void InterimSession::startCold() {
  PoweredAlto* const cold = coldAlto();
  connect(cold);
  _screen.show(cold->screen());
  delete _powered;
  _powered = cold;
}

void InterimSession::connect(PoweredAlto* powered) {
  for (const auto& [unit, pack] : _packs) {
    powered->loadPack(unit, pack);
  }
  for (const auto& [drive, pack] : _tridentPacks) {
    powered->loadTridentPack(drive, pack);
  }
  connectSoundOf(powered);
  powered->alto()->connectSeekObserver(&_seekNoises);
  powered->alto()->connectSheetObserver(&_sheetNoises);
  if (_hasLoudspeaker) {
    powered->plugLoudspeaker();
  }
  if (_hyTypePrinter != nullptr) {
    plugHyTypePrinterInto(powered);
  }
  powered->alto()->connectPageSink(&_printedPages);
  powered->alto()->connectHostInterface(_cable);
  if (_transceiver != nullptr) {
    powered->alto()->plugInto(_transceiver);
  }
}

void InterimSession::holdBootKeys(const std::vector<AltoKey>& keys) {
  _bootKeys = keys;
  input()->holdToBoot(_bootKeys);
}

void InterimSession::powerOff() {
  if (_transceiver != nullptr) {
    _transceiver->powerOff();
  }
  tellThatItIsOff();
  startCold();
  _isOff = true;
}

void InterimSession::powerOn() {
  _cable->receivePending();
  startCold();
  input()->holdToBoot(_bootKeys);
  _isOff = false;
}

bool InterimSession::isOff() const {
  return _isOff;
}

AltoHardware* InterimSession::machine() {
  return _powered->alto()->machine();
}

void InterimSession::loadPack(DiskUnit unit, DiskPack* pack) {
  _packs[unit] = pack;
  _powered->loadPack(unit, pack);
}

void InterimSession::loadTridentPack(int drive, DiskPack* pack) {
  _tridentPacks[drive] = pack;
  _powered->loadTridentPack(drive, pack);
}

void InterimSession::connectAudioSink(AudioSink* sink) {
  _audioSink = sink;
  connectSoundOf(_powered);
}

void InterimSession::connectSoundOf(PoweredAlto* powered) {
  powered->connectLoudspeaker(_audioSink);
  if (_hasAudioDAC) {
    powered->connectAudioDAC(_audioSink);
  }
}

void InterimSession::connectNoises(HardwareNoiseSink* noises) {
  _noises = noises;
  _seekNoises.connect(noises);
  _sheetNoises.connect(noises);
  if (_hyTypePrinter != nullptr) {
    _hyTypePrinter->connectNoises(noises);
  }
  if (_isOff) {
    tellThatItIsOff();
  }
}

void InterimSession::tellThatItRuns() {
  if (!_isOff) {
    _noises->writeNoise(cycles(), HardwareNoise::RUNNING, SharedConversions::toInt(_packs.size()));
    if (_powered->alto()->isPrinting()) {
      _noises->writeNoise(cycles(), HardwareNoise::PRINTING, 1);
    }
  }
}

void InterimSession::tellThatItIsOff() {
  _noises->writeNoise(cycles(), HardwareNoise::SWITCHED_OFF, 0);
}

void InterimSession::plugAudioDAC() {
  _hasAudioDAC = true;
  _powered->connectAudioDAC(_audioSink);
}

void InterimSession::plugLoudspeaker() {
  _hasLoudspeaker = true;
  _powered->plugLoudspeaker();
}

void InterimSession::plugHyTypePrinter() {
  delete _hyTypePrinter;
  _hyTypePrinter = new HyTypePrinter();
  _hyTypePrinter->connect(&_printedPages);
  _hyTypePrinter->connectNoises(_noises);
  plugHyTypePrinterInto(_powered);
}

const HyTypeWork& InterimSession::typing() const {
  return _hyTypePrinter != nullptr ? _hyTypePrinter->work() : _noTyping;
}

const CableActivity& InterimSession::cableActivity() const {
  return _transceiver != nullptr ? _transceiver->activity() : _silence;
}

void InterimSession::plugHyTypePrinterInto(PoweredAlto* powered) {
  _hyTypePrinter->plugged();
  powered->alto()->plugIntoUtilityPort(_hyTypePrinter);
}

void InterimSession::plugIntoCable(EthernetCable* cable) {
  _cable = cable;
  _powered->alto()->connectHostInterface(cable);
}

void InterimSession::missPackets() {
  _cable->dropPending();
}

void InterimSession::deliverPrintedPages() {
  _printedPages.deliverTo(&_printTray);
}

const PrintTray& InterimSession::printTray() const {
  return _printTray;
}

void InterimSession::putBackInPrintTray(const PrintedPage& page) {
  _printTray.putBack(page);
}

const AltoScreen* InterimSession::screen() const {
  return &_screen;
}

PacedInput* InterimSession::input() {
  return _powered->alto()->input();
}

HostPointer* InterimSession::pointer() {
  return _powered->pointer();
}

void InterimSession::step() {
  if (_isOff) {
    return;
  }
  startFrame(_host->nowMillis());
  _powered->alto()->run(_powered->pacer()->cyclesFor(_frameStartMillis));
  endFrame();
}

void InterimSession::startFrame(double startMillis) {
  _haltedAtFrameStart = _powered->alto()->isHalted();
  _frameStartMillis   = startMillis;
  _powered->mouseFollower()->step();
  _cable->receivePending();
}

void InterimSession::plugInto(EthernetTransceiver* transceiver) {
  delete _transceiver;
  _transceiver = new PoweredTransceiver(transceiver);
  _powered->alto()->plugInto(_transceiver);
}

void InterimSession::cycle() {
  _powered->alto()->cycle();
}

void InterimSession::endFrame() {
  deliverPrintedPages();
  tellThatItRuns();
  _host->showFrame();
  measureSpeed(_frameStartMillis);
  _host->showActivity(*_powered->activity(), _powered->alto()->isHalted());
  _powered->activity()->startFrame();
  if (_hyTypePrinter != nullptr) {
    _hyTypePrinter->startFrame(_powered->alto()->cycles());
  }
  if (_transceiver != nullptr) {
    _transceiver->startFrame();
  }
  showHaltOnce(_haltedAtFrameStart);
}

void InterimSession::measureSpeed(double startMillis) {
  if (_powered->speedMeter()->frameRan(_powered->alto()->cycles(), startMillis, _host->nowMillis())) {
    _host->showSpeed(_powered->speedMeter()->speed());
  }
}

void InterimSession::showHaltOnce(bool wasHalted) {
  if (!wasHalted && _powered->alto()->isHalted()) {
    _host->showHalt(_powered->alto()->haltReason(), _powered->alto()->cycles());
  }
}

long long InterimSession::cycles() const {
  return _powered->alto()->cycles();
}

bool InterimSession::isHalted() const {
  return _isOff || _powered->alto()->isHalted();
}

const std::string& InterimSession::haltReason() const {
  return _powered->alto()->haltReason();
}

void InterimSession::saveTo(SnapshotWriter* writer) const {
  _powered->alto()->saveTo(writer);
  writer->writeBool(OFF, _isOff);
  if (_hyTypePrinter != nullptr) {
    writer->openSection(HYTYPE);
    _hyTypePrinter->saveTo(writer);
    writer->closeSection();
  }
}

void InterimSession::restoreFrom(SnapshotReader* reader) {
  _powered->alto()->restoreFrom(reader);
  _isOff = reader->readBool(OFF, false);
  if (_hyTypePrinter != nullptr && reader->has(HYTYPE)) {
    reader->openSection(HYTYPE);
    _hyTypePrinter->restoreFrom(reader);
    reader->closeSection();
  }
  _powered->alto()->input()->pacer()->releaseAll();
  _powered->activity()->startFrame();
}

#include "EthernetController.hpp"

#include "microcode/Task.hpp"
#include "timing/AltoTiming.hpp"
#include "words/Word16.hpp"


EthernetController::EthernetController(Scheduler* scheduler, PriorityEncoder* wakeups, int hostAddress) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _hostAddress(hostAddress),
  _transmission(),
  _carrierSense(),
  _packetTransceiver(scheduler),
  _transceiver(&_packetTransceiver),
  _transceiverSignals(),
  _countdownWakeupObserver(),
  _inputState(EthernetInputState::RECEIVER_OFF),
  _inGone(false),
  _outGone(false),
  _iocmd(0),
  _outputBusy(false),
  _inputBusy(false),
  _countdownWakeup(false),
  _endOfTransmission(false),
  _deferring(false),
  _transmitting(false),
  _checksumTransmitted(false),
  _collision(false),
  _dataLate(false),
  _writeLatchFull(false),
  _writeLatch(0),
  _fifo()
{
}

void EthernetController::reset() {
  _transmission.connect(this);
  _carrierSense.connect(this);
  _transceiverSignals.connect(this);
  _countdownWakeupObserver.connect(this);
  _packetTransceiver.attach(&_transceiverSignals);
  _countdownWakeup = false;
  resetInterface();
}

void EthernetController::connectHostInterface(PacketEncapsulation* hostInterface) {
  _packetTransceiver.connect(hostInterface);
  _transceiver = &_packetTransceiver;
}

void EthernetController::connectTransceiver(EthernetTransceiver* transceiver) {
  _transceiver = transceiver;
  _transceiver->attach(&_transceiverSignals);
}

void EthernetController::addEventsTo(ScheduledEvents* events) {
  events->add("Ethernet word transmission", &_transmission);
  events->add("Ethernet carrier sense", &_carrierSense);
  _packetTransceiver.addEventsTo(events);
}

void EthernetController::carrierStarted() {
  if (_inputState == EthernetInputState::RECEIVER_WAITING) {
    _inputState = EthernetInputState::RECEIVING;
  }
}

void EthernetController::wordReceived(unsigned short word) {
  if (_inputState == EthernetInputState::RECEIVING) {
    latchIncomingWord(word);
    writeLatchToFIFO();
    if (_fifo.count() >= FIFO_WAKEUP_WORDS) {
      wakeEther();
    }
  }
}

void EthernetController::carrierEnded() {
  if (_inputState == EthernetInputState::RECEIVING) {
    endInput();
  }
}

void EthernetController::collisionDetected() {
  _collision = true;
  wakeEther();
}

unsigned short EthernetController::rsnf() const {
  return Word16::fromInt(UNDRIVEN_BUS_0_TO_7 | _hostAddress);
}

void EthernetController::startf(unsigned short bus) {
  const int command = bus & IOCMD_BITS;
  if (command != 0) {
    _iocmd |= command;
    wakeEther();
  }
}

int EthernetController::iocmd() const {
  return _iocmd;
}

unsigned short EthernetController::status() const {
  const int commandsIssued = IOCMD_STATUS & ~(_iocmd << IOCMD_STATUS_SHIFT);
  const int noDataLate     = _dataLate ? 0 : NO_DATA_LATE;
  const int noCollision    = _collision ? 0 : NO_COLLISION;
  return Word16::fromInt(STATUS_ALWAYS_SET | noDataLate | noCollision | NO_BAD_CRC | commandsIssued | COMPLETE);
}

bool EthernetController::dataLate() const {
  return _dataLate;
}

bool EthernetController::collision() const {
  return _collision;
}

bool EthernetController::operationDone() const {
  return _outGone || (_inGone && !_inputBusy);
}

bool EthernetController::post() const {
  return dataLate() || _iocmd != 0 || operationDone();
}

bool EthernetController::isBusy() const {
  return _inputState != EthernetInputState::RECEIVER_OFF || _outputBusy;
}

bool EthernetController::fifoEmpty() const {
  return _fifo.isEmpty();
}

void EthernetController::resetInterface() {
  if (_transmitting) {
    _transmitting = false;
    _transceiver->abortTransmission();
  }
  _iocmd             = 0;
  _outputBusy        = false;
  _inputBusy         = false;
  _inGone            = false;
  _outGone           = false;
  _endOfTransmission = false;
  _deferring         = false;
  _collision         = false;
  _dataLate          = false;
  _writeLatchFull    = false;
  _inputState        = EthernetInputState::RECEIVER_OFF;
  _fifo.clear();
  blockEther();
}

unsigned short EthernetController::lookInputFIFO() const {
  return _fifo.first();
}

unsigned short EthernetController::readInputFIFO() {
  if (fifoEmpty() && !isBusy()) {
    return _fifo.first();
  }
  const unsigned short word = _fifo.take();
  writeLatchToFIFO();
  if (_fifo.count() < FIFO_WAKEUP_WORDS) {
    if (_inGone) {
      goInputGone();
    } else {
      blockEther();
    }
  }
  return word;
}

void EthernetController::writeOutputFIFO(unsigned short word) {
  _fifo.load(word);
  if (isFIFOFullForOutput()) {
    blockEther();
    startTransmitting();
  }
}

void EthernetController::startOutput() {
  _outputBusy = true;
  wakeEther();
}

void EthernetController::endTransmission() {
  _endOfTransmission = true;
  blockEther();
  startTransmitting();
}

void EthernetController::startTransmitting() {
  if (!isReadyToTransmit()) {
    return;
  }
  if (_transceiver->carrier()) {
    _deferring = true;
    _scheduler->reschedule(&_carrierSense, AltoTiming::CYCLE_NANOSECONDS);
    return;
  }
  _deferring           = false;
  _transmitting        = true;
  _checksumTransmitted = false;
  transmitWord();
}

bool EthernetController::isReadyToTransmit() const {
  return _outputBusy && !_transmitting && (isFIFOFullForOutput() || _endOfTransmission);
}

bool EthernetController::isFIFOFullForOutput() const {
  return _fifo.count() >= FIFO_FULL_FOR_OUTPUT;
}

void EthernetController::senseCarrier() {
  if (_deferring) {
    _deferring = false;
    startTransmitting();
  }
}

void EthernetController::transmitWord() {
  if (!_transmitting) {
    return;
  }
  if (!_fifo.isEmpty()) {
    _transceiver->transmit(_fifo.take());
    if (!_endOfTransmission && !isFIFOFullForOutput()) {
      wakeEther();
    }
  } else if (!_checksumTransmitted) {
    _transceiver->transmit(EthernetPacket::UNCOMPUTED_CHECKSUM);
    _checksumTransmitted = true;
  } else {
    endOutput();
    return;
  }
  _scheduler->reschedule(&_transmission, EthernetTiming::WORD_NANOSECONDS);
}

void EthernetController::endOutput() {
  _transmitting = false;
  _outputBusy   = false;
  _outGone      = true;
  _transceiver->endTransmission();
  wakeEther();
}

void EthernetController::startInput() {
  _inputState = EthernetInputState::RECEIVER_WAITING;
  _inputBusy  = true;
}

void EthernetController::latchIncomingWord(unsigned short word) {
  if (_writeLatchFull) {
    _dataLate = true;
    wakeEther();
  } else {
    _writeLatch     = word;
    _writeLatchFull = true;
  }
}

void EthernetController::writeLatchToFIFO() {
  if (_writeLatchFull && _fifo.count() < FIFO_FULL_FOR_INPUT) {
    _fifo.load(_writeLatch);
    _writeLatchFull = false;
  }
}

void EthernetController::endInput() {
  _inGone     = true;
  _inputState = EthernetInputState::RECEIVER_DONE;
  if (_fifo.count() < FIFO_WAKEUP_WORDS) {
    goInputGone();
  } else {
    wakeEther();
  }
}

void EthernetController::goInputGone() {
  _inputBusy = false;
  wakeEther();
}

void EthernetController::enableCountdownWakeup() {
  _countdownWakeup = true;
}

MRTWakeupObserver* EthernetController::mrtWakeupObserver() {
  return &_countdownWakeupObserver;
}

void EthernetController::mrtWakeup() {
  if (_countdownWakeup) {
    wakeEther();
  }
}

void EthernetController::etherRunning() {
  if (_countdownWakeup) {
    _countdownWakeup = false;
    if (!post() && !inputDataReady()) {
      blockEther();
    }
  }
}

bool EthernetController::inputDataReady() const {
  return _inputBusy && _fifo.count() >= FIFO_WAKEUP_WORDS;
}

void EthernetController::wakeEther() {
  _wakeups->assertWakeup(Task::ETHER);
}

void EthernetController::blockEther() {
  _wakeups->removeWakeup(Task::ETHER);
}

void EthernetController::saveTo(SnapshotWriter* writer) const {
  writer->writeInt(_hostAddress);
  _packetTransceiver.saveTo(writer);
  writer->writeInt((int) _inputState);
  writer->writeBool(_inGone);
  writer->writeBool(_outGone);
  writer->writeInt(_iocmd);
  writer->writeBool(_outputBusy);
  writer->writeBool(_inputBusy);
  writer->writeBool(_countdownWakeup);
  writer->writeBool(_endOfTransmission);
  writer->writeBool(_deferring);
  writer->writeBool(_transmitting);
  writer->writeBool(_checksumTransmitted);
  writer->writeBool(_collision);
  writer->writeBool(_dataLate);
  writer->writeBool(_writeLatchFull);
  writer->writeWord(_writeLatch);
  writer->writeFIFO(_fifo);
}

void EthernetController::restoreFrom(SnapshotReader* reader) {
  _hostAddress         = reader->readInt();
  _packetTransceiver.restoreFrom(reader);
  _inputState          = (EthernetInputState) reader->readInt();
  _inGone              = reader->readBool();
  _outGone             = reader->readBool();
  _iocmd               = reader->readInt();
  _outputBusy          = reader->readBool();
  _inputBusy           = reader->readBool();
  _countdownWakeup     = reader->readBool();
  _endOfTransmission   = reader->readBool();
  _deferring           = reader->readBool();
  _transmitting        = reader->readBool();
  _checksumTransmitted = reader->readBool();
  _collision           = reader->readBool();
  _dataLate            = reader->readBool();
  _writeLatchFull      = reader->readBool();
  _writeLatch          = reader->readWord();
  reader->readFIFO(&_fifo);
}

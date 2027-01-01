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
  _noTransceiverObserver(),
  _countdownWakeupObserver(),
  _inputState(EthernetInputState::RECEIVER_OFF),
  _outputState(EthernetOutputState::TRANSMITTER_OFF),
  _packetEnd(EthernetPacketEnd::WHOLE),
  _inGone(false),
  _outGone(false),
  _iocmd(0),
  _outputBusy(false),
  _inputBusy(false),
  _countdownWakeup(false),
  _endOfTransmission(false),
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
  _packetTransceiver.connectEvents();
  _transceiver->attach(&_transceiverSignals);
  _countdownWakeup = false;
  resetInterface();
}

void EthernetController::connectHostInterface(PacketEncapsulation* hostInterface) {
  _packetTransceiver.connect(hostInterface);
  connectTransceiver(&_packetTransceiver);
}

void EthernetController::connectTransceiver(EthernetTransceiver* transceiver) {
  _transceiver->attach(&_noTransceiverObserver);
  _transceiver = transceiver;
  _transceiver->attach(&_transceiverSignals);
}

void EthernetController::registerEvents() {
  _scheduler->add("Ethernet word transmission", &_transmission);
  _scheduler->add("Ethernet carrier sense", &_carrierSense);
  _packetTransceiver.registerEvents();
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

void EthernetController::carrierEnded(EthernetPacketEnd end) {
  if (_inputState == EthernetInputState::RECEIVING) {
    endInput(end);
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
  const int noBadCRC       = _packetEnd == EthernetPacketEnd::WHOLE ? NO_BAD_CRC : 0;
  const int complete       = _packetEnd == EthernetPacketEnd::INCOMPLETE ? 0 : COMPLETE;
  return Word16::fromInt(STATUS_ALWAYS_SET | noDataLate | noCollision | noBadCRC | commandsIssued | complete);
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
  if (isTransmitting()) {
    _transceiver->abortTransmission();
  }
  _iocmd             = 0;
  _outputBusy        = false;
  _inputBusy         = false;
  _packetEnd         = EthernetPacketEnd::WHOLE;
  _inGone            = false;
  _outGone           = false;
  _endOfTransmission = false;
  _collision         = false;
  _dataLate          = false;
  _writeLatchFull    = false;
  _inputState        = EthernetInputState::RECEIVER_OFF;
  _outputState       = EthernetOutputState::TRANSMITTER_OFF;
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
      removeDataWakeup();
    }
  }
  return word;
}

void EthernetController::writeOutputFIFO(unsigned short word) {
  _fifo.load(word);
  if (isFIFOFullForOutput()) {
    removeDataWakeup();
    startTransmitting();
  }
}

void EthernetController::startOutput() {
  _outputBusy = true;
  wakeEther();
}

void EthernetController::endTransmission() {
  _endOfTransmission = true;
  removeDataWakeup();
  startTransmitting();
}

void EthernetController::startTransmitting() {
  if (!isReadyToTransmit()) {
    return;
  }
  if (_transceiver->carrier()) {
    _outputState = EthernetOutputState::TRANSMITTER_DEFERRING;
    _scheduler->reschedule(&_carrierSense, AltoTiming::NOMINAL_CYCLE_NANOSECONDS);
    return;
  }
  _outputState = EthernetOutputState::TRANSMITTING_DATA;
  transmitWord();
}

bool EthernetController::isTransmitting() const {
  return _outputState == EthernetOutputState::TRANSMITTING_DATA || _outputState == EthernetOutputState::TRANSMITTING_CRC;
}

bool EthernetController::isReadyToTransmit() const {
  return _outputBusy && !isTransmitting() && (isFIFOFullForOutput() || _endOfTransmission);
}

bool EthernetController::isFIFOFullForOutput() const {
  return _fifo.count() >= FIFO_FULL_FOR_OUTPUT;
}

void EthernetController::senseCarrier() {
  if (_outputState == EthernetOutputState::TRANSMITTER_DEFERRING) {
    _outputState = EthernetOutputState::TRANSMITTER_OFF;
    startTransmitting();
  }
}

void EthernetController::transmitWord() {
  if (!isTransmitting()) {
    return;
  }
  if (!_fifo.isEmpty()) {
    _transceiver->transmit(_fifo.take());
    if (!_endOfTransmission && !isFIFOFullForOutput()) {
      wakeEther();
    }
  } else if (_outputState == EthernetOutputState::TRANSMITTING_DATA) {
    _transceiver->transmit(EthernetPacket::UNCOMPUTED_CHECKSUM);
    _outputState = EthernetOutputState::TRANSMITTING_CRC;
  } else {
    endOutput();
    return;
  }
  _scheduler->reschedule(&_transmission, EthernetTiming::WORD_NANOSECONDS);
}

void EthernetController::endOutput() {
  _outputState = EthernetOutputState::TRANSMITTER_OFF;
  _outputBusy  = false;
  _outGone     = true;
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

void EthernetController::endInput(EthernetPacketEnd end) {
  _packetEnd  = end;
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
    removeDataWakeup();
  }
}

void EthernetController::removeDataWakeup() {
  if (!post() && !_collision && !inputDataReady()) {
    blockEther();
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
  writer->writeInt("hostAddress", _hostAddress);
  writer->openSection("packet transceiver");
  _packetTransceiver.saveTo(writer);
  writer->closeSection();
  writer->writeInt("inputState", (int) _inputState);
  writer->writeInt("outputState", (int) _outputState);
  writer->writeInt("packetEnd", (int) _packetEnd);
  writer->writeBool("INGONE", _inGone);
  writer->writeBool("OUTGONE", _outGone);
  writer->writeInt("IOCMD", _iocmd);
  writer->writeBool("outputBusy", _outputBusy);
  writer->writeBool("inputBusy", _inputBusy);
  writer->writeBool("countdownWakeup", _countdownWakeup);
  writer->writeBool("endOfTransmission", _endOfTransmission);
  writer->writeBool("collision", _collision);
  writer->writeBool("dataLate", _dataLate);
  writer->writeBool("writeLatchFull", _writeLatchFull);
  writer->writeWord("writeLatch", _writeLatch);
  writer->openSection("FIFO");
  _fifo.saveTo(writer);
  writer->closeSection();
}

void EthernetController::restoreFrom(SnapshotReader* reader) {
  _hostAddress       = reader->readInt("hostAddress", _hostAddress);
  reader->openSection("packet transceiver");
  _packetTransceiver.restoreFrom(reader);
  reader->closeSection();
  _inputState        = (EthernetInputState) reader->readInt("inputState", (int) _inputState);
  _outputState       = (EthernetOutputState) reader->readInt("outputState", (int) _outputState);
  _packetEnd         = (EthernetPacketEnd) reader->readInt("packetEnd", (int) _packetEnd);
  _inGone            = reader->readBool("INGONE", _inGone);
  _outGone           = reader->readBool("OUTGONE", _outGone);
  _iocmd             = reader->readInt("IOCMD", _iocmd);
  _outputBusy        = reader->readBool("outputBusy", _outputBusy);
  _inputBusy         = reader->readBool("inputBusy", _inputBusy);
  _countdownWakeup   = reader->readBool("countdownWakeup", _countdownWakeup);
  _endOfTransmission = reader->readBool("endOfTransmission", _endOfTransmission);
  _collision         = reader->readBool("collision", _collision);
  _dataLate          = reader->readBool("dataLate", _dataLate);
  _writeLatchFull    = reader->readBool("writeLatchFull", _writeLatchFull);
  _writeLatch        = reader->readWord("writeLatch", _writeLatch);
  reader->openSection("FIFO");
  _fifo.restoreFrom(reader);
  reader->closeSection();
}

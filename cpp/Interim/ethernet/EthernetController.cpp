#include "EthernetController.hpp"

#include "microcode/Task.hpp"
#include "words/Word16.hpp"


EthernetController::EthernetController(Scheduler* scheduler, PriorityEncoder* wakeups, int hostAddress) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _hostAddress(hostAddress),
  _transmission(),
  _noHostInterface(),
  _hostInterface(&_noHostInterface),
  _outgoingPacket(),
  _packetArrival(),
  _inputPoll(),
  _countdownWakeupObserver(),
  _inputState(EthernetInputState::RECEIVER_OFF),
  _incomingPacket(),
  _incomingWord(0),
  _inputPollActive(false),
  _inGone(false),
  _outGone(false),
  _iocmd(0),
  _outputBusy(false),
  _inputBusy(false),
  _countdownWakeup(false),
  _endOfTransmission(false),
  _dataLate(false),
  _writeLatchFull(false),
  _writeLatch(0),
  _fifo()
{
}

void EthernetController::reset() {
  _transmission.connect(this);
  _inputPoll.connect(this);
  _packetArrival.connect(this);
  _countdownWakeupObserver.connect(this);
  _inputPollActive = false;
  _countdownWakeup = false;
  resetInterface();
}

void EthernetController::connectHostInterface(PacketEncapsulation* hostInterface) {
  _hostInterface = hostInterface;
  _hostInterface->registerReceiver(&_packetArrival);
}

void EthernetController::hostPacketReceived(const EthernetPacket& packet) {
  if (_inputState == EthernetInputState::RECEIVER_WAITING) {
    _incomingPacket.copyFrom(packet);
    _incomingWord = 0;
    _inputState   = EthernetInputState::RECEIVING;
  }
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
  return Word16::fromInt(STATUS_ALWAYS_SET | noDataLate | NO_COLLISION | NO_BAD_CRC | commandsIssued | COMPLETE);
}

bool EthernetController::dataLate() const {
  return _dataLate;
}

bool EthernetController::collision() const {
  return false;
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
  _iocmd          = 0;
  _outputBusy     = false;
  _inputBusy      = false;
  _inGone         = false;
  _outGone        = false;
  _dataLate       = false;
  _writeLatchFull = false;
  _inputState     = EthernetInputState::RECEIVER_OFF;
  _outgoingPacket.clear();
  _incomingPacket.clear();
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
  if (_fifo.count() == FIFO_FULL_FOR_OUTPUT) {
    if (_outputBusy) {
      transmitFIFO(false);
    }
    blockEther();
  }
}

void EthernetController::startOutput() {
  _outputBusy = true;
  wakeEther();
}

void EthernetController::endTransmission() {
  transmitFIFO(true);
  blockEther();
}

void EthernetController::transmitFIFO(bool end) {
  _endOfTransmission = end;
  _scheduler->reschedule(&_transmission, TRANSMISSION_NANOSECONDS);
}

void EthernetController::fifoTransmitted() {
  if (!_outputBusy) {
    return;
  }
  appendFIFOToOutgoingPacket();
  _fifo.clear();
  if (_endOfTransmission) {
    _outputBusy = false;
    _outGone    = true;
    sendOutgoingPacket();
  }
  wakeEther();
}

void EthernetController::appendFIFOToOutgoingPacket() {
  for (int word = 0; word < _fifo.count(); word++) {
    _outgoingPacket.append(_fifo.word(word));
  }
}

void EthernetController::sendOutgoingPacket() {
  _hostInterface->send(_outgoingPacket);
  _outgoingPacket.clear();
}

void EthernetController::startInput() {
  _incomingPacket.clear();
  _inputState = EthernetInputState::RECEIVER_WAITING;
  _inputBusy  = true;
  if (!_inputPollActive) {
    _scheduler->schedule(&_inputPoll, INPUT_POLL_NANOSECONDS);
    _inputPollActive = true;
  }
}

void EthernetController::pollInput(long long skew) {
  if (_inputState == EthernetInputState::RECEIVING) {
    receiveWord();
  } else if (_inputState != EthernetInputState::RECEIVER_WAITING) {
    _inputPollActive = false;
  }
  if (_inputPollActive) {
    _scheduler->schedule(&_inputPoll, INPUT_POLL_NANOSECONDS - skew);
  }
}

void EthernetController::receiveWord() {
  latchIncomingWord(nextIncomingWord());
  writeLatchToFIFO();
  if (isIncomingPacketDone()) {
    endInput();
  }
  if (_fifo.count() >= FIFO_WAKEUP_WORDS) {
    wakeEther();
  }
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

unsigned short EthernetController::nextIncomingWord() {
  const int index = _incomingWord;
  _incomingWord++;
  return index < _incomingPacket.length() ? _incomingPacket.word(index) : UNCOMPUTED_CHECKSUM;
}

bool EthernetController::isIncomingPacketDone() const {
  return _incomingWord > _incomingPacket.length();
}

void EthernetController::endInput() {
  _inGone          = true;
  _inputState      = EthernetInputState::RECEIVER_DONE;
  _inputPollActive = false;
  _incomingPacket.clear();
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

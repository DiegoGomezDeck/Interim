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
  _status(0),
  _outputBusy(false),
  _inputBusy(false),
  _countdownWakeup(false),
  _endOfTransmission(false),
  _fifoFirst(0),
  _fifoCount(0)
{
  for (int word = 0; word < FIFO_WORDS; word++) {
    _fifo[word] = 0;
  }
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
  _iocmd = bus & IOCMD_BITS;
  wakeEther();
}

int EthernetController::iocmd() const {
  return _iocmd;
}

unsigned short EthernetController::status() const {
  return _status;
}

bool EthernetController::dataLate() const {
  return false;
}

bool EthernetController::collision() const {
  return false;
}

bool EthernetController::operationDone() const {
  return _outGone || (_inGone && !_inputBusy);
}

bool EthernetController::fifoEmpty() const {
  return _fifoCount == 0;
}

void EthernetController::resetInterface() {
  _status     = Word16::fromInt(STATUS_ALWAYS_SET | NO_DATA_LATE | NO_COLLISION | NO_BAD_CRC | IOCMD_STATUS | COMPLETE);
  _iocmd      = 0;
  _outputBusy = false;
  _inputBusy  = false;
  _inGone     = false;
  _outGone    = false;
  _inputState = EthernetInputState::RECEIVER_OFF;
  _outgoingPacket.clear();
  _incomingPacket.clear();
  clearFIFO();
  blockEther();
}

unsigned short EthernetController::lookInputFIFO() const {
  return fifoEmpty() ? 0 : _fifo[_fifoFirst];
}

unsigned short EthernetController::readInputFIFO() {
  if (fifoEmpty()) {
    return 0;
  }
  const unsigned short word = _fifo[_fifoFirst];
  _fifoFirst = (_fifoFirst + 1) % FIFO_WORDS;
  _fifoCount--;
  if (_fifoCount < FIFO_WAKEUP_WORDS) {
    if (_inGone) {
      _inputBusy = false;
      wakeEther();
    } else {
      blockEther();
    }
  }
  return word;
}

void EthernetController::writeOutputFIFO(unsigned short word) {
  if (_fifoCount == FIFO_WORDS) {
    _fifoFirst = (_fifoFirst + 1) % FIFO_WORDS;
    _fifoCount--;
  }
  pushFIFO(word);
  if (_fifoCount == FIFO_FULL_FOR_OUTPUT) {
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
  clearFIFO();
  if (_endOfTransmission) {
    _outputBusy = false;
    _outGone    = true;
    sendOutgoingPacket();
  }
  wakeEther();
}

void EthernetController::appendFIFOToOutgoingPacket() {
  for (int word = 0; word < _fifoCount; word++) {
    _outgoingPacket.append(_fifo[(_fifoFirst + word) % FIFO_WORDS]);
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
  blockEther();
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
  if (_fifoCount >= FIFO_WORDS) {
    return;
  }
  pushFIFO(nextIncomingWord());
  if (isIncomingPacketDone()) {
    endInput();
  }
  if (_fifoCount >= FIFO_WAKEUP_WORDS) {
    wakeEther();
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
    blockEther();
  }
}

void EthernetController::pushFIFO(unsigned short word) {
  _fifo[(_fifoFirst + _fifoCount) % FIFO_WORDS] = word;
  _fifoCount++;
}

void EthernetController::clearFIFO() {
  _fifoFirst = 0;
  _fifoCount = 0;
}

void EthernetController::wakeEther() {
  _wakeups->assertWakeup(Task::ETHER);
}

void EthernetController::blockEther() {
  _wakeups->removeWakeup(Task::ETHER);
}

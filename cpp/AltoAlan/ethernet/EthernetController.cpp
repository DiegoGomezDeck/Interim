#include "EthernetController.hpp"

#include "cpu/Task.hpp"
#include "words/Word16.hpp"


EthernetController::EthernetController(Scheduler* scheduler, PriorityEncoder* wakeups, int hostAddress) :
  _scheduler(scheduler),
  _wakeups(wakeups),
  _hostAddress(hostAddress),
  _transmission(),
  _noHostInterface(),
  _hostInterface(&_noHostInterface),
  _outgoingPacket(),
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
  _countdownWakeup = false;
  _outgoingPacket.clear();
  resetInterface();
}

void EthernetController::attachHostInterface(PacketEncapsulation* hostInterface) {
  _hostInterface = hostInterface;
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
  return !_outputBusy && !_inputBusy;
}

bool EthernetController::fifoEmpty() const {
  return _fifoCount == 0;
}

void EthernetController::resetInterface() {
  _status     = Word16::fromInt(STATUS_ALWAYS_SET | NO_DATA_LATE | NO_COLLISION | NO_BAD_CRC | IOCMD_STATUS | COMPLETE);
  _iocmd      = 0;
  _outputBusy = false;
  _inputBusy  = false;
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
    blockEther();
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
  _scheduler->schedule(&_transmission, TRANSMISSION_NANOSECONDS);
}

void EthernetController::fifoTransmitted() {
  if (!_outputBusy) {
    return;
  }
  appendFIFOToOutgoingPacket();
  clearFIFO();
  if (_endOfTransmission) {
    _outputBusy = false;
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
  _inputBusy = true;
  blockEther();
}

void EthernetController::enableCountdownWakeup() {
  _countdownWakeup = true;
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

#include "EthernetController.hpp"

#include "cpu/Task.hpp"
#include "words/Word16.hpp"


EthernetController::EthernetController(PriorityEncoder* wakeups, int hostAddress) :
  _wakeups(wakeups),
  _hostAddress(hostAddress),
  _iocmd(0)
{
}

unsigned short EthernetController::rsnf() const {
  return Word16::fromInt(UNDRIVEN_BUS_0_TO_7 | _hostAddress);
}

void EthernetController::startf(unsigned short bus) {
  _iocmd = bus & IOCMD_BITS;
  _wakeups->assertWakeup(Task::ETHER);
}

int EthernetController::iocmd() const {
  return _iocmd;
}

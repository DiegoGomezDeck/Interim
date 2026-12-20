#include "PriorityEncoderPARTWakeup.hpp"

#include "microcode/Task.hpp"


PriorityEncoderPARTWakeup::PriorityEncoderPARTWakeup(PriorityEncoder* wakeups) :
  _wakeups(wakeups)
{
}

void PriorityEncoderPARTWakeup::wakePART() {
  _wakeups->assertWakeup(Task::PART);
}

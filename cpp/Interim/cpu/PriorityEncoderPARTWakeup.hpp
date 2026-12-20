#ifndef PriorityEncoderPARTWakeup_hpp
#define PriorityEncoderPARTWakeup_hpp

#include "cpu/PriorityEncoder.hpp"
#include "memory/PARTWakeup.hpp"


class PriorityEncoderPARTWakeup : public PARTWakeup {
private:
  PriorityEncoder* const _wakeups;

public:
  explicit PriorityEncoderPARTWakeup(PriorityEncoder* wakeups);

  void wakePART();

};


#endif

#ifndef TridentSectorPulse_hpp
#define TridentSectorPulse_hpp

#include "timing/ScheduledEvent.hpp"

class TridentController;


class TridentSectorPulse : public ScheduledEvent {
private:
  TridentController* _controller;

public:
  TridentSectorPulse();

  void connect(TridentController* controller);

  void fire(long long skew);

};


#endif

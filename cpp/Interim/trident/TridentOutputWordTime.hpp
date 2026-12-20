#ifndef TridentOutputWordTime_hpp
#define TridentOutputWordTime_hpp

#include "timing/ScheduledEvent.hpp"

class TridentController;


class TridentOutputWordTime : public ScheduledEvent {
private:
  TridentController* _controller;

public:
  TridentOutputWordTime();

  void connect(TridentController* controller);

  void fire(long long skew);

};


#endif

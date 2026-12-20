#ifndef TridentReadWordTime_hpp
#define TridentReadWordTime_hpp

#include "timing/ScheduledEvent.hpp"

class TridentController;


class TridentReadWordTime : public ScheduledEvent {
private:
  TridentController* _controller;

public:
  TridentReadWordTime();

  void connect(TridentController* controller);

  void fire(long long skew);

};


#endif

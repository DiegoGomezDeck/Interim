#ifndef DisplayDWTWakeupClock_hpp
#define DisplayDWTWakeupClock_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayDWTWakeupClock : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayDWTWakeupClock();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

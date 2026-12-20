#ifndef DisplayCURTWakeupClock_hpp
#define DisplayCURTWakeupClock_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayCURTWakeupClock : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayCURTWakeupClock();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

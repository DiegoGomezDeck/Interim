#ifndef DisplayVerticalBlankPulse_hpp
#define DisplayVerticalBlankPulse_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayVerticalBlankPulse : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayVerticalBlankPulse();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

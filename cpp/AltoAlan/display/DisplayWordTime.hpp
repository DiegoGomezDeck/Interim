#ifndef DisplayWordTime_hpp
#define DisplayWordTime_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayWordTime : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayWordTime();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

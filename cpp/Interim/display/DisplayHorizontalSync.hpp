#ifndef DisplayHorizontalSync_hpp
#define DisplayHorizontalSync_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayHorizontalSync : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayHorizontalSync();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

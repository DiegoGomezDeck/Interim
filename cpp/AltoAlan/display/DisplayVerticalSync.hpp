#ifndef DisplayVerticalSync_hpp
#define DisplayVerticalSync_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayVerticalSync : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayVerticalSync();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

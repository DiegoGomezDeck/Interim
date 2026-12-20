#ifndef DisplayEvenFieldFlip_hpp
#define DisplayEvenFieldFlip_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayEvenFieldFlip : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayEvenFieldFlip();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

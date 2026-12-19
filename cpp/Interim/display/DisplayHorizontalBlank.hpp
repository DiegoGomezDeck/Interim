#ifndef DisplayHorizontalBlank_hpp
#define DisplayHorizontalBlank_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayHorizontalBlank : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayHorizontalBlank();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

#ifndef DisplayVerticalBlankEnd_hpp
#define DisplayVerticalBlankEnd_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayVerticalBlankEnd : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayVerticalBlankEnd();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

#ifndef DisplayScanlineEnd_hpp
#define DisplayScanlineEnd_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayScanlineEnd : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayScanlineEnd();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

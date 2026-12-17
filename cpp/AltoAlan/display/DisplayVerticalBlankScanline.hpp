#ifndef DisplayVerticalBlankScanline_hpp
#define DisplayVerticalBlankScanline_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayVerticalBlankScanline : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayVerticalBlankScanline();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

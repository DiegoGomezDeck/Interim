#ifndef DisplayIntermediateBufferLoad_hpp
#define DisplayIntermediateBufferLoad_hpp

#include "timing/ScheduledEvent.hpp"

class DisplayController;


class DisplayIntermediateBufferLoad : public ScheduledEvent {
private:
  DisplayController* _controller;

public:
  DisplayIntermediateBufferLoad();

  void connect(DisplayController* controller);

  void fire(long long skew);

};


#endif

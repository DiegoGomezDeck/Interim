#ifndef OrbitRefreshTimer_hpp
#define OrbitRefreshTimer_hpp

#include "timing/ScheduledEvent.hpp"

class OrbitController;


class OrbitRefreshTimer : public ScheduledEvent {
private:
  OrbitController* _controller;

public:
  OrbitRefreshTimer();

  void connect(OrbitController* controller);

  void fire(long long skew);

};


#endif

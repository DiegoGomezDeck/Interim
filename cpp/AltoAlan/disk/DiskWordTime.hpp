#ifndef DiskWordTime_hpp
#define DiskWordTime_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskWordTime : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskWordTime();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

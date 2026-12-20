#ifndef DiskReadyOneShot_hpp
#define DiskReadyOneShot_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskReadyOneShot : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskReadyOneShot();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

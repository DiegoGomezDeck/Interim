#ifndef DiskSectorPulse_hpp
#define DiskSectorPulse_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskSectorPulse : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskSectorPulse();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

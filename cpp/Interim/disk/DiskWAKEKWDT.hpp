#ifndef DiskWAKEKWDT_hpp
#define DiskWAKEKWDT_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskWAKEKWDT : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskWAKEKWDT();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

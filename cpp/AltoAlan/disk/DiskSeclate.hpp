#ifndef DiskSeclate_hpp
#define DiskSeclate_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskSeclate : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskSeclate();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

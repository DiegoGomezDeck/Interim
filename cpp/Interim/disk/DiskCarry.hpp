#ifndef DiskCarry_hpp
#define DiskCarry_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskCarry : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskCarry();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

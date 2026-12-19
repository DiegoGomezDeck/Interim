#ifndef DiskSeekEnd_hpp
#define DiskSeekEnd_hpp

#include "disk/DiskUnit.hpp"
#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskSeekEnd : public ScheduledEvent {
private:
  DiskController* _controller;
  DiskUnit        _unit;

public:
  DiskSeekEnd();

  void connect(DiskController* controller, DiskUnit unit);

  void fire(long long skew);

};


#endif

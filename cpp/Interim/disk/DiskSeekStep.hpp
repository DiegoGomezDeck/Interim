#ifndef DiskSeekStep_hpp
#define DiskSeekStep_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskSeekStep : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskSeekStep();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

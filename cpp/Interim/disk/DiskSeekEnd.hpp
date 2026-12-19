#ifndef DiskSeekEnd_hpp
#define DiskSeekEnd_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskSeekEnd : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskSeekEnd();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

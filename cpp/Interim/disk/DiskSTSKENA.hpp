#ifndef DiskSTSKENA_hpp
#define DiskSTSKENA_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskSTSKENA : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskSTSKENA();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

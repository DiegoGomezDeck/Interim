#ifndef DiskStrobon_hpp
#define DiskStrobon_hpp

#include "timing/ScheduledEvent.hpp"

class DiskController;


class DiskStrobon : public ScheduledEvent {
private:
  DiskController* _controller;

public:
  DiskStrobon();

  void connect(DiskController* controller);

  void fire(long long skew);

};


#endif

#ifndef EthernetInputPoll_hpp
#define EthernetInputPoll_hpp

#include "timing/ScheduledEvent.hpp"

class EthernetController;


class EthernetInputPoll : public ScheduledEvent {
private:
  EthernetController* _controller;

public:
  EthernetInputPoll();

  void connect(EthernetController* controller);

  void fire(long long skew);

};


#endif

#ifndef EthernetWordTransmission_hpp
#define EthernetWordTransmission_hpp

#include "timing/ScheduledEvent.hpp"

class EthernetController;


class EthernetWordTransmission : public ScheduledEvent {
private:
  EthernetController* _controller;

public:
  EthernetWordTransmission();

  void connect(EthernetController* controller);

  void fire(long long skew);

};


#endif

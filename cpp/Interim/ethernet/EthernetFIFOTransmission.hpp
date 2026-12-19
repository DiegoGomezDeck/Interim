#ifndef EthernetFIFOTransmission_hpp
#define EthernetFIFOTransmission_hpp

#include "timing/ScheduledEvent.hpp"

class EthernetController;


class EthernetFIFOTransmission : public ScheduledEvent {
private:
  EthernetController* _controller;

public:
  EthernetFIFOTransmission();

  void connect(EthernetController* controller);

  void fire(long long skew);

};


#endif

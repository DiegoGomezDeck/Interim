#ifndef EthernetCarrierSense_hpp
#define EthernetCarrierSense_hpp

#include "timing/ScheduledEvent.hpp"

class EthernetController;


class EthernetCarrierSense : public ScheduledEvent {
private:
  EthernetController* _controller;

public:
  EthernetCarrierSense();

  void connect(EthernetController* controller);

  void fire(long long skew);

};


#endif

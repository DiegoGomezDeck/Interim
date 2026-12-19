#ifndef EthernetCountdownWakeup_hpp
#define EthernetCountdownWakeup_hpp

#include "display/MRTWakeupObserver.hpp"

class EthernetController;


class EthernetCountdownWakeup : public MRTWakeupObserver {
private:
  EthernetController* _controller;

public:
  EthernetCountdownWakeup();

  void connect(EthernetController* controller);

  void mrtWakeup();

};


#endif

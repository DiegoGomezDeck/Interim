#ifndef EthernetTransceiverSignals_hpp
#define EthernetTransceiverSignals_hpp

#include "ethernet/EthernetTransceiverObserver.hpp"

class EthernetController;


class EthernetTransceiverSignals : public EthernetTransceiverObserver {
private:
  EthernetController* _controller;

public:
  EthernetTransceiverSignals();

  void connect(EthernetController* controller);

  void carrierStarted();

  void wordReceived(unsigned short word);

  void carrierEnded(EthernetPacketEnd end);

  void collisionDetected();

};


#endif

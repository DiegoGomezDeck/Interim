#ifndef NoEthernetTransceiverObserver_hpp
#define NoEthernetTransceiverObserver_hpp

#include "ethernet/EthernetTransceiverObserver.hpp"


class NoEthernetTransceiverObserver : public EthernetTransceiverObserver {
public:
  void carrierStarted();

  void wordReceived(unsigned short word);

  void carrierEnded(EthernetPacketEnd end);

  void collisionDetected();

};


#endif

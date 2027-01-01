#ifndef EthernetHubPort_hpp
#define EthernetHubPort_hpp

#include "ethernet/EthernetCableEvent.hpp"
#include "ethernet/EthernetCableQueue.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/EthernetTransceiverObserver.hpp"
#include "ethernet/NoEthernetTransceiverObserver.hpp"
#include "timing/CycleClock.hpp"


class EthernetHubPort : public EthernetTransceiver, public CycleClock {
private:
  static const unsigned short NO_WORD = 0;

  NoEthernetTransceiverObserver _noObserver;
  EthernetTransceiverObserver*  _observer;
  long long                     _cycles;
  bool                          _transmitting;
  bool                          _collisionDetected;
  long long                     _lastWordArrival;
  int                           _signalsHeard;
  EthernetCableQueue            _sent;
  EthernetCableQueue            _arriving;

  long long lastBitArrival() const;

  void stopTransmitting(long long arrival, EthernetCableEvent event);

  void hearNext();

  void detectCollision();

public:
  EthernetHubPort();

  void pluggedAt(long long cycle);

  void attach(EthernetTransceiverObserver* observer);

  bool carrier() const;

  void transmit(unsigned short word);

  void endTransmission();

  void abortTransmission();

  long long cycles() const;

  void cycle();

  void hearArrived();

  EthernetCableQueue* sent();

  EthernetCableQueue* arriving();

  bool isSilent() const;

};


#endif

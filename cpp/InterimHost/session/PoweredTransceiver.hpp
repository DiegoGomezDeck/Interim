#ifndef PoweredTransceiver_hpp
#define PoweredTransceiver_hpp

#include "activity/CableActivity.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/EthernetTransceiverObserver.hpp"
#include "ethernet/NoEthernetTransceiverObserver.hpp"


class PoweredTransceiver : public EthernetTransceiver, public EthernetTransceiverObserver {
private:
  EthernetTransceiver* const    _cable;
  NoEthernetTransceiverObserver _noObserver;
  EthernetTransceiverObserver*  _observer;
  bool                          _isTransmitting;
  CableActivity                 _activity;

public:
  explicit PoweredTransceiver(EthernetTransceiver* cable);

  void attach(EthernetTransceiverObserver* observer) override;

  bool carrier() const override;

  void transmit(unsigned short word) override;

  void endTransmission() override;

  void abortTransmission() override;

  void carrierStarted() override;

  void wordReceived(unsigned short word) override;

  void carrierEnded(EthernetPacketEnd end) override;

  void collisionDetected() override;

  void powerOff();

  const CableActivity& activity() const;

  void startFrame();

};


#endif

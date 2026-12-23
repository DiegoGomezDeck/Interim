#ifndef PoweredTransceiver_hpp
#define PoweredTransceiver_hpp

#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/EthernetTransceiverObserver.hpp"


class PoweredTransceiver : public EthernetTransceiver {
private:
  EthernetTransceiver* const _cable;
  bool                       _isTransmitting;

public:
  explicit PoweredTransceiver(EthernetTransceiver* cable);

  void attach(EthernetTransceiverObserver* observer) override;

  bool carrier() const override;

  void transmit(unsigned short word) override;

  void endTransmission() override;

  void abortTransmission() override;

  void powerOff();

};


#endif

#ifndef EthernetTransceiverSpy_hpp
#define EthernetTransceiverSpy_hpp

#include "ethernet/EthernetTransceiver.hpp"
#include "timing/CycleClock.hpp"

#include <stddef.h>
#include <vector>


class EthernetTransceiverSpy : public EthernetTransceiver {
private:
  const CycleClock*            _clock;
  EthernetTransceiverObserver* _observer;
  std::vector<unsigned short>  _words;
  std::vector<long long>       _cycles;
  int                          _ends;
  int                          _aborts;
  long long                    _endCycle;
  bool                         _carrier;

public:
  explicit EthernetTransceiverSpy(const CycleClock* clock) :
  _clock(clock),
  _observer(NULL),
  _words(),
  _cycles(),
  _ends(0),
  _aborts(0),
  _endCycle(-1),
  _carrier(false)
  {
  }

  void attach(EthernetTransceiverObserver* observer) override {
    _observer = observer;
  }

  void detectCollision() {
    _observer->collisionDetected();
  }

  void deliver(const std::vector<unsigned short>& words, EthernetPacketEnd end) {
    _observer->carrierStarted();
    for (unsigned short word : words) {
      _observer->wordReceived(word);
    }
    _observer->carrierEnded(end);
  }

  bool hasObserver() const {
    return _observer != NULL;
  }

  bool carrier() const override {
    return _carrier;
  }

  void setCarrier(bool carrier) {
    _carrier = carrier;
  }

  void transmit(unsigned short word) override {
    _words.push_back(word);
    _cycles.push_back(_clock->cycles());
  }

  void endTransmission() override {
    _ends++;
    _endCycle = _clock->cycles();
  }

  void abortTransmission() override {
    _aborts++;
  }

  const std::vector<unsigned short>& words() const {
    return _words;
  }

  const std::vector<long long>& cycles() const {
    return _cycles;
  }

  int ends() const {
    return _ends;
  }

  int aborts() const {
    return _aborts;
  }

  long long endCycle() const {
    return _endCycle;
  }
};


#endif

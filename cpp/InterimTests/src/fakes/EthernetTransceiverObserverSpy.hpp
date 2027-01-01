#ifndef EthernetTransceiverObserverSpy_hpp
#define EthernetTransceiverObserverSpy_hpp

#include "ethernet/EthernetTransceiverObserver.hpp"
#include "timing/CycleClock.hpp"

#include <vector>


class EthernetTransceiverObserverSpy : public EthernetTransceiverObserver {
private:
  const CycleClock*              _clock;
  std::vector<long long>         _carrierStarts;
  std::vector<unsigned short>    _words;
  std::vector<long long>         _wordCycles;
  std::vector<long long>         _carrierEnds;
  std::vector<EthernetPacketEnd> _packetEnds;
  std::vector<long long>         _collisions;

public:
  explicit EthernetTransceiverObserverSpy(const CycleClock* clock) :
  _clock(clock),
  _carrierStarts(),
  _words(),
  _wordCycles(),
  _carrierEnds(),
  _packetEnds(),
  _collisions()
  {
  }

  void carrierStarted() override {
    _carrierStarts.push_back(_clock->cycles());
  }

  void wordReceived(unsigned short word) override {
    _words.push_back(word);
    _wordCycles.push_back(_clock->cycles());
  }

  void carrierEnded(EthernetPacketEnd end) override {
    _packetEnds.push_back(end);
    _carrierEnds.push_back(_clock->cycles());
  }

  void collisionDetected() override {
    _collisions.push_back(_clock->cycles());
  }

  const std::vector<long long>& collisions() const {
    return _collisions;
  }

  const std::vector<long long>& carrierStarts() const {
    return _carrierStarts;
  }

  const std::vector<unsigned short>& words() const {
    return _words;
  }

  const std::vector<long long>& wordCycles() const {
    return _wordCycles;
  }

  const std::vector<long long>& carrierEnds() const {
    return _carrierEnds;
  }

  const std::vector<EthernetPacketEnd>& packetEnds() const {
    return _packetEnds;
  }
};


#endif

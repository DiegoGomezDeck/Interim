#ifndef EthernetStationFake_hpp
#define EthernetStationFake_hpp

#include "ethernet/EthernetStation.hpp"
#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/EthernetTransceiverObserver.hpp"

#include <stddef.h>
#include <vector>


class EthernetStationFake : public EthernetStation, public EthernetTransceiverObserver {
private:
  static const int WORD_CYCLES = 32;

  EthernetTransceiver*                     _transceiver;
  std::vector<unsigned short>              _sending;
  size_t                                   _nextWord;
  int                                      _cyclesToNextWord;
  bool                                     _transmitting;
  std::vector<unsigned short>              _incoming;
  std::vector<std::vector<unsigned short>> _received;
  long long                                _cycles;

public:
  EthernetStationFake() :
    _transceiver(NULL),
    _sending(),
    _nextWord(0),
    _cyclesToNextWord(0),
    _transmitting(false),
    _incoming(),
    _received(),
    _cycles(0)
  {
  }

  void plugInto(EthernetTransceiver* transceiver) override {
    _transceiver = transceiver;
    _transceiver->attach(this);
  }

  bool isHalted() const override {
    return false;
  }

  void send(const std::vector<unsigned short>& words) {
    const unsigned short checksum = 0177777;
    _sending                      = words;
    _sending.push_back(checksum);
    _nextWord         = 0;
    _cyclesToNextWord = 0;
    _transmitting     = true;
  }

  long long cycles() const override {
    return _cycles;
  }

  void cycle() override {
    _cycles++;
    if (!_transmitting || (_nextWord == 0 && _transceiver->carrier())) {
      return;
    }
    if (_cyclesToNextWord > 0) {
      _cyclesToNextWord--;
      return;
    }
    if (_nextWord < _sending.size()) {
      _transceiver->transmit(_sending[_nextWord]);
      _nextWord++;
      _cyclesToNextWord = WORD_CYCLES - 1;
    } else {
      _transceiver->endTransmission();
      _transmitting = false;
    }
  }

  void carrierStarted() override {
    _incoming.clear();
  }

  void wordReceived(unsigned short word) override {
    _incoming.push_back(word);
  }

  void carrierEnded(EthernetPacketEnd) override {
    if (!_incoming.empty()) {
      _incoming.pop_back();
      _received.push_back(_incoming);
    }
  }

  void collisionDetected() override {
  }

  const std::vector<std::vector<unsigned short>>& received() const {
    return _received;
  }
};


#endif

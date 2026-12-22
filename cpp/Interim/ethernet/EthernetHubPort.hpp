#ifndef EthernetHubPort_hpp
#define EthernetHubPort_hpp

#include "ethernet/EthernetTransceiver.hpp"
#include "ethernet/EthernetTransceiverObserver.hpp"
#include "ethernet/NoEthernetTransceiverObserver.hpp"
#include "words/RingIndex.hpp"

class EthernetHub;


class EthernetHubPort : public EthernetTransceiver {
private:
  static const int       WORDS_ON_CABLE = 4;
  static const long long NO_CYCLE       = -1;

  EthernetHub* const            _hub;
  NoEthernetTransceiverObserver _noObserver;
  EthernetTransceiverObserver*  _observer;
  bool                          _transmitting;
  bool                          _collisionDetected;
  long long                     _signalStart;
  long long                     _signalEnd;
  unsigned short                _words[WORDS_ON_CABLE];
  long long                     _wordArrivals[WORDS_ON_CABLE];
  RingIndex                     _ring;

  void stopTransmitting();

  void forgetWordsAfter(long long cycle);

public:
  explicit EthernetHubPort(EthernetHub* hub);

  void attach(EthernetTransceiverObserver* observer);

  bool carrier() const;

  void transmit(unsigned short word);

  void endTransmission();

  void abortTransmission();

  bool startsSignalAt(long long cycle) const;

  bool endsSignalAt(long long cycle) const;

  bool isSignallingAt(long long cycle) const;

  bool hasWordAt(long long cycle) const;

  bool isTransmitting() const;

  bool isBusyAt(long long cycle) const;

  unsigned short takeWord();

  void carrierStarted();

  void wordReceived(unsigned short word);

  void carrierEnded();

  void collisionDetected();

};


#endif

#ifndef EthernetTransceiverObserver_hpp
#define EthernetTransceiverObserver_hpp


class EthernetTransceiverObserver {
public:
  virtual ~EthernetTransceiverObserver() {
  }

  virtual void carrierStarted() = 0;

  virtual void wordReceived(unsigned short word) = 0;

  virtual void carrierEnded() = 0;

  virtual void collisionDetected() = 0;

};


#endif

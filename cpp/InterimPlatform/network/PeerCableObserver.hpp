#ifndef PeerCableObserver_hpp
#define PeerCableObserver_hpp

#include <string>


class PeerCableObserver {
public:
  virtual ~PeerCableObserver() {
  }

  virtual void couldNotSendTo(const std::string& peer) = 0;

};


#endif

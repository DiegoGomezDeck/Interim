#ifndef PeerCableObserverSpy_hpp
#define PeerCableObserverSpy_hpp

#include "network/PeerCableObserver.hpp"

#include <string>
#include <vector>


class PeerCableObserverSpy : public PeerCableObserver {
private:
  std::vector<std::string> _unreachedPeers;

public:
  const std::vector<std::string>& unreachedPeers() const {
    return _unreachedPeers;
  }

  void couldNotSendTo(const std::string& peer) override {
    _unreachedPeers.push_back(peer);
  }
};


#endif

#ifndef PeerObserverSpy_hpp
#define PeerObserverSpy_hpp

#include "network/PeerObserver.hpp"

#include <string>
#include <vector>


class PeerObserverSpy : public PeerObserver {
private:
  std::vector<std::string> _joined;
  std::vector<std::string> _left;

public:
  const std::vector<std::string>& joined() const {
    return _joined;
  }

  const std::vector<std::string>& left() const {
    return _left;
  }

  void peerJoined(const std::string& name, const std::string& address) override {
    _joined.push_back(name + " at " + address);
  }

  void peerLeft(const std::string& name, const std::string& address) override {
    _left.push_back(name + " at " + address);
  }

};


#endif

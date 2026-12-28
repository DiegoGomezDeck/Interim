#ifndef NoPeerObserver_hpp
#define NoPeerObserver_hpp

#include "network/PeerObserver.hpp"

#include <string>


class NoPeerObserver : public PeerObserver {
public:
  void peerJoined(const std::string& name, const std::string& address) override;

  void peerLeft(const std::string& name, const std::string& address) override;

};


#endif

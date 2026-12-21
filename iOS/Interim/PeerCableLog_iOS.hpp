#ifndef PeerCableLog_iOS_hpp
#define PeerCableLog_iOS_hpp

#include "network/PeerCableObserver.hpp"

#include <string>


class PeerCableLog_iOS : public PeerCableObserver {
public:
  static std::string lineFor(const std::string& peer);

  void couldNotSendTo(const std::string& peer) override;

};


#endif

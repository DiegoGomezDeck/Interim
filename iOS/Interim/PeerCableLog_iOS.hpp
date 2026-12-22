#ifndef PeerCableLog_iOS_hpp
#define PeerCableLog_iOS_hpp

#include "network/CableObserver.hpp"

#include <string>


class PeerCableLog_iOS : public CableObserver {
public:
  static std::string lineFor(const std::string& peer);

  void couldNotSendTo(const std::string& peer) override;

};


#endif

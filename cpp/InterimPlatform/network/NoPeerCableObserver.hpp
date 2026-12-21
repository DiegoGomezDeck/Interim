#ifndef NoPeerCableObserver_hpp
#define NoPeerCableObserver_hpp

#include "network/PeerCableObserver.hpp"

#include <string>


class NoPeerCableObserver : public PeerCableObserver {
public:
  void couldNotSendTo(const std::string& peer) override;

};


#endif

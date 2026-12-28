#ifndef PeerObserver_hpp
#define PeerObserver_hpp

#include <string>


class PeerObserver {
public:
  virtual ~PeerObserver() {
  }

  virtual void peerJoined(const std::string& name, const std::string& address) = 0;

  virtual void peerLeft(const std::string& name, const std::string& address) = 0;

};


#endif

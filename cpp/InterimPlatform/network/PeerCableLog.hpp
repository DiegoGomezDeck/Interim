#ifndef PeerCableLog_hpp
#define PeerCableLog_hpp

#include "log/LogSink.hpp"
#include "network/CableObserver.hpp"
#include "network/PeerObserver.hpp"

#include <set>
#include <string>


class PeerCableLog : public CableObserver, public PeerObserver {
private:
  LogSink* const        _sink;
  std::set<std::string> _unreached;

public:
  explicit PeerCableLog(LogSink* sink);

  PeerCableLog(const PeerCableLog&) = delete;

  PeerCableLog& operator=(const PeerCableLog&) = delete;

  void couldNotSendTo(const std::string& peer) override;

  void peerJoined(const std::string& name, const std::string& address) override;

  void peerLeft(const std::string& name, const std::string& address) override;

};


#endif

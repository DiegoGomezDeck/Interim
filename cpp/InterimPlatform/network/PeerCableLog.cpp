#include "PeerCableLog.hpp"

#include "log/LogText.hpp"


PeerCableLog::PeerCableLog(LogSink* sink) :
  _sink(sink),
  _unreached()
{
}

void PeerCableLog::couldNotSendTo(const std::string& peer) {
  if (_unreached.insert(peer).second) {
    _sink->write(LogText::couldNotSendTo(peer));
  }
}

void PeerCableLog::peerJoined(const std::string& name, const std::string& address) {
  _unreached.erase(name);
  _sink->write(LogText::peerJoined(address));
}

void PeerCableLog::peerLeft(const std::string& name, const std::string& address) {
  _unreached.erase(name);
  _sink->write(LogText::peerLeft(address));
}

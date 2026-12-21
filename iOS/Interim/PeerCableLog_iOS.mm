#import "PeerCableLog_iOS.hpp"

#include <os/log.h>


std::string PeerCableLog_iOS::lineFor(const std::string& peer) {
  return "Interim cable: could not send a packet to " + peer;
}

void PeerCableLog_iOS::couldNotSendTo(const std::string& peer) {
  os_log(OS_LOG_DEFAULT, "%{public}s", lineFor(peer).c_str());
}

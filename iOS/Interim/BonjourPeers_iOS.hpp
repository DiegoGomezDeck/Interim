#ifndef BonjourPeers_iOS_hpp
#define BonjourPeers_iOS_hpp

#include "DNSServiceCalls_iOS.hpp"
#include "network/PeerCable.hpp"

#include <dns_sd.h>
#include <map>
#include <memory>
#include <string>
#include <sys/socket.h>
#include <utility>


class BonjourPeers_iOS {
public:
  static constexpr const char* SERVICE_TYPE = "_interim-alto._udp";

private:
  struct Lookup {
    BonjourPeers_iOS* peers;
    std::string       name;
    std::string       address;
    uint16_t          port;
    DNSServiceRef     service;
  };

  typedef std::pair<std::string, uint32_t> NameOnInterface;

  const DNSServiceCalls_iOS&                         _calls;
  PeerCable* const                                   _cable;
  DNSServiceRef                                      _connection;
  DNSServiceRef                                      _advertising;
  DNSServiceRef                                      _browsing;
  std::map<NameOnInterface, std::unique_ptr<Lookup>> _lookups;

  static void DNSSD_API advertised(DNSServiceRef service, DNSServiceFlags flags, DNSServiceErrorType error, const char* name, const char* type, const char* domain, void* context);

  static void DNSSD_API browsed(DNSServiceRef service, DNSServiceFlags flags, uint32_t interfaceIndex, DNSServiceErrorType error, const char* name, const char* type, const char* domain, void* context);

  static void DNSSD_API resolved(DNSServiceRef service, DNSServiceFlags flags, uint32_t interfaceIndex, DNSServiceErrorType error, const char* fullName, const char* host, uint16_t port, uint16_t textLength, const unsigned char* text, void* context);

  static void DNSSD_API addressed(DNSServiceRef service, DNSServiceFlags flags, uint32_t interfaceIndex, DNSServiceErrorType error, const char* host, const struct sockaddr* address, uint32_t timeToLive, void* context);

  static std::string uniqueName();

  void advertise();

  void browse();

  void found(const std::string& name, uint32_t interfaceIndex, const char* type, const char* domain);

  void lost(const std::string& name, uint32_t interfaceIndex);

  void forget(const std::string& name, uint32_t interfaceIndex);

  void joinAnyAddressed(const std::string& name);

public:
  explicit BonjourPeers_iOS(PeerCable* cable);

  BonjourPeers_iOS(const DNSServiceCalls_iOS& calls, PeerCable* cable);

  BonjourPeers_iOS(const BonjourPeers_iOS&) = delete;

  BonjourPeers_iOS& operator=(const BonjourPeers_iOS&) = delete;

  ~BonjourPeers_iOS();

};


#endif

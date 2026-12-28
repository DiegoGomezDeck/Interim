#import "BonjourPeers_iOS.hpp"

#import "LogSink_iOS.hpp"

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>

#include "log/LogText.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>


static const DNSServiceCalls_iOS SYSTEM_DNS_SERVICE_CALLS;

static void log(const std::string& event, DNSServiceErrorType error) {
  LogSink_iOS().write(LogText::of(event + ": " + std::to_string(error)));
}

BonjourPeers_iOS::BonjourPeers_iOS(PeerCable* cable) :
  BonjourPeers_iOS(SYSTEM_DNS_SERVICE_CALLS, cable)
{
}

BonjourPeers_iOS::BonjourPeers_iOS(const DNSServiceCalls_iOS& calls, PeerCable* cable) :
  _calls(calls),
  _cable(cable),
  _connection(NULL),
  _advertising(NULL),
  _browsing(NULL),
  _lookups()
{
  const DNSServiceErrorType error = _calls.connect(&_connection);
  if (error != kDNSServiceErr_NoError) {
    log("no Bonjour for the peer cable", error);
    _connection = NULL;
    return;
  }
  advertise();
  browse();
}

BonjourPeers_iOS::~BonjourPeers_iOS() {
  for (const auto& lookup : _lookups) {
    if (lookup.second->service != NULL) {
      _calls.deallocate(lookup.second->service);
    }
  }
  if (_browsing != NULL) {
    _calls.deallocate(_browsing);
  }
  if (_advertising != NULL) {
    _calls.deallocate(_advertising);
  }
  if (_connection != NULL) {
    _calls.deallocate(_connection);
  }
}

std::string BonjourPeers_iOS::uniqueName() {
  return [NSString stringWithFormat:@"%@ %@", UIDevice.currentDevice.model, NSUUID.UUID.UUIDString].UTF8String;
}

void BonjourPeers_iOS::advertise() {
  const std::string name = uniqueName();
  _cable->nameItself(name);
  _advertising                    = _connection;
  const DNSServiceErrorType error = _calls.registerService(&_advertising, name.c_str(), SERVICE_TYPE, (uint16_t) _cable->localPort(), advertised, this);
  if (error != kDNSServiceErr_NoError) {
    log("the peer cable is not advertised", error);
    _advertising = NULL;
  }
}

void BonjourPeers_iOS::browse() {
  _browsing                       = _connection;
  const DNSServiceErrorType error = _calls.browse(&_browsing, SERVICE_TYPE, browsed, this);
  if (error != kDNSServiceErr_NoError) {
    log("the peer cable finds no peers", error);
    _browsing = NULL;
  }
}

void DNSSD_API BonjourPeers_iOS::advertised(DNSServiceRef, DNSServiceFlags flags, DNSServiceErrorType error, const char* name, const char*, const char*, void* context) {
  BonjourPeers_iOS* const peers = static_cast<BonjourPeers_iOS*>(context);
  if (error != kDNSServiceErr_NoError) {
    log("the peer cable is not advertised", error);
    return;
  }
  if ((flags & kDNSServiceFlagsAdd) != 0) {
    peers->_cable->nameItself(name);
  }
}

void DNSSD_API BonjourPeers_iOS::browsed(DNSServiceRef, DNSServiceFlags flags, uint32_t interfaceIndex, DNSServiceErrorType error, const char* name, const char* type, const char* domain,
                                         void* context) {
  BonjourPeers_iOS* const peers = static_cast<BonjourPeers_iOS*>(context);
  if (error != kDNSServiceErr_NoError) {
    log("the peer cable finds no peers", error);
    return;
  }
  if ((flags & kDNSServiceFlagsAdd) != 0) {
    peers->found(name, interfaceIndex, type, domain);
  }
  else {
    peers->lost(name, interfaceIndex);
  }
}

void BonjourPeers_iOS::found(const std::string& name, uint32_t interfaceIndex, const char* type, const char* domain) {
  forget(name, interfaceIndex);
  std::unique_ptr<Lookup>   lookup(new Lookup{this, name, "", 0, _connection});
  const DNSServiceErrorType error = _calls.resolve(&lookup->service, interfaceIndex, name, type, domain, resolved, lookup.get());
  if (error != kDNSServiceErr_NoError) {
    log("the peer " + name + " is not resolved", error);
    return;
  }
  _lookups[NameOnInterface(name, interfaceIndex)] = std::move(lookup);
}

void DNSSD_API BonjourPeers_iOS::resolved(DNSServiceRef, DNSServiceFlags, uint32_t interfaceIndex, DNSServiceErrorType error, const char*, const char* host, uint16_t port, uint16_t,
                                          const unsigned char*, void* context) {
  Lookup* const lookup = static_cast<Lookup*>(context);
  if (error != kDNSServiceErr_NoError) {
    log("the peer " + lookup->name + " is not resolved yet", error);
    return;
  }
  lookup->peers->_calls.deallocate(lookup->service);
  lookup->port                    = ntohs(port);
  lookup->service                 = lookup->peers->_connection;
  const DNSServiceErrorType asked = lookup->peers->_calls.getIPv4Address(&lookup->service, interfaceIndex, host, addressed, lookup);
  if (asked != kDNSServiceErr_NoError) {
    log("the peer " + lookup->name + " has no address", asked);
    lookup->service = NULL;
  }
}

void DNSSD_API BonjourPeers_iOS::addressed(DNSServiceRef, DNSServiceFlags, uint32_t, DNSServiceErrorType error, const char*, const struct sockaddr* address, uint32_t, void* context) {
  Lookup* const lookup = static_cast<Lookup*>(context);
  if (error != kDNSServiceErr_NoError || address == NULL || address->sa_family != AF_INET) {
    return;
  }
  char text[INET_ADDRSTRLEN] = {};
  inet_ntop(AF_INET, &reinterpret_cast<const sockaddr_in*>(address)->sin_addr, text, (socklen_t) sizeof(text));
  lookup->peers->_calls.deallocate(lookup->service);
  lookup->service = NULL;
  lookup->address = text;
  lookup->peers->_cable->joinPeer(lookup->name, lookup->address, lookup->port);
}

void BonjourPeers_iOS::lost(const std::string& name, uint32_t interfaceIndex) {
  forget(name, interfaceIndex);
  _cable->leavePeer(name);
  joinAnyAddressed(name);
}

void BonjourPeers_iOS::forget(const std::string& name, uint32_t interfaceIndex) {
  const auto lookup = _lookups.find(NameOnInterface(name, interfaceIndex));
  if (lookup == _lookups.end()) {
    return;
  }
  if (lookup->second->service != NULL) {
    _calls.deallocate(lookup->second->service);
  }
  _lookups.erase(lookup);
}

void BonjourPeers_iOS::joinAnyAddressed(const std::string& name) {
  for (const auto& lookup : _lookups) {
    if (lookup.second->name == name && !lookup.second->address.empty()) {
      _cable->joinPeer(name, lookup.second->address, lookup.second->port);
    }
  }
}

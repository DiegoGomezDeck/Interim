#import "DNSServiceCalls_iOS.hpp"

#include <arpa/inet.h>
#include <dispatch/dispatch.h>


DNSServiceCalls_iOS::DNSServiceCalls_iOS() {
}

DNSServiceCalls_iOS::~DNSServiceCalls_iOS() {
}

DNSServiceErrorType DNSServiceCalls_iOS::connect(DNSServiceRef* connection) const {
  const DNSServiceErrorType error = DNSServiceCreateConnection(connection);
  if (error == kDNSServiceErr_NoError) {
    DNSServiceSetDispatchQueue(*connection, dispatch_get_main_queue());
  }
  return error;
}

DNSServiceErrorType DNSServiceCalls_iOS::registerService(DNSServiceRef* service, const char* name, const char* type, uint16_t port, DNSServiceRegisterReply reply, void* context) const {
  return DNSServiceRegister(service, kDNSServiceFlagsShareConnection, kDNSServiceInterfaceIndexAny, name, type, NULL, NULL, htons(port), 0, NULL, reply, context);
}

DNSServiceErrorType DNSServiceCalls_iOS::browse(DNSServiceRef* service, const char* type, DNSServiceBrowseReply reply, void* context) const {
  return DNSServiceBrowse(service, kDNSServiceFlagsShareConnection, kDNSServiceInterfaceIndexAny, type, NULL, reply, context);
}

DNSServiceErrorType DNSServiceCalls_iOS::resolve(DNSServiceRef* service, uint32_t interfaceIndex, const std::string& name, const char* type, const char* domain, DNSServiceResolveReply reply,
                                                 void* context) const {
  return DNSServiceResolve(service, kDNSServiceFlagsShareConnection, interfaceIndex, name.c_str(), type, domain, reply, context);
}

DNSServiceErrorType DNSServiceCalls_iOS::getIPv4Address(DNSServiceRef* service, uint32_t interfaceIndex, const char* host, DNSServiceGetAddrInfoReply reply, void* context) const {
  return DNSServiceGetAddrInfo(service, kDNSServiceFlagsShareConnection, interfaceIndex, kDNSServiceProtocol_IPv4, host, reply, context);
}

void DNSServiceCalls_iOS::deallocate(DNSServiceRef service) const {
  DNSServiceRefDeallocate(service);
}

#ifndef DNSServiceCalls_iOS_hpp
#define DNSServiceCalls_iOS_hpp

#include <dns_sd.h>
#include <string>


class DNSServiceCalls_iOS {
public:
  DNSServiceCalls_iOS();

  virtual ~DNSServiceCalls_iOS();

  virtual DNSServiceErrorType connect(DNSServiceRef* connection) const;

  virtual DNSServiceErrorType registerService(DNSServiceRef* service, const char* name, const char* type, uint16_t port, DNSServiceRegisterReply reply, void* context) const;

  virtual DNSServiceErrorType browse(DNSServiceRef* service, const char* type, DNSServiceBrowseReply reply, void* context) const;

  virtual DNSServiceErrorType resolve(DNSServiceRef* service, uint32_t interfaceIndex, const std::string& name, const char* type, const char* domain, DNSServiceResolveReply reply, void* context) const;

  virtual DNSServiceErrorType getIPv4Address(DNSServiceRef* service, uint32_t interfaceIndex, const char* host, DNSServiceGetAddrInfoReply reply, void* context) const;

  virtual void deallocate(DNSServiceRef service) const;

};


#endif

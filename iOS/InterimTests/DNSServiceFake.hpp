#ifndef DNSServiceFake_hpp
#define DNSServiceFake_hpp

#include "DNSServiceCalls_iOS.hpp"

#include <arpa/inet.h>
#include <map>
#include <netinet/in.h>
#include <string>
#include <vector>


class DNSServiceFake : public DNSServiceCalls_iOS {
private:
  struct Question {
    std::string                name;
    uint32_t                   interfaceIndex;
    DNSServiceRegisterReply    registered;
    DNSServiceBrowseReply      browsed;
    DNSServiceResolveReply     resolved;
    DNSServiceGetAddrInfoReply addressed;
    void*                      context;
  };

  mutable std::map<DNSServiceRef, Question> _questions;
  mutable std::vector<std::string>          _advertisedNames;
  mutable uintptr_t                         _lastReference;

  static std::string hostOf(const std::string& name) {
    return name + ".local.";
  }

  DNSServiceErrorType ask(DNSServiceRef* service, const Question& question) const {
    *service             = reinterpret_cast<DNSServiceRef>(++_lastReference);
    _questions[*service] = question;
    return kDNSServiceErr_NoError;
  }

  std::map<DNSServiceRef, Question> questionsAbout(const std::string& name, uint32_t interfaceIndex) const {
    std::map<DNSServiceRef, Question> questions;
    for (const auto& question : _questions) {
      if (question.second.name == name && question.second.interfaceIndex == interfaceIndex) {
        questions.insert(question);
      }
    }
    return questions;
  }

  void tellBrowsers(DNSServiceFlags flags, const std::string& name, uint32_t interfaceIndex) const {
    const std::map<DNSServiceRef, Question> questions = _questions;
    for (const auto& question : questions) {
      if (question.second.browsed != nullptr) {
        question.second.browsed(question.first, flags, interfaceIndex, kDNSServiceErr_NoError, name.c_str(), "_interim-alto._udp.", "local.", question.second.context);
      }
    }
  }

  void tellResolvers(const std::string& name, uint32_t interfaceIndex, DNSServiceErrorType error, int port) const {
    for (const auto& question : questionsAbout(name, interfaceIndex)) {
      if (question.second.resolved != nullptr) {
        question.second.resolved(question.first, 0, interfaceIndex, error, name.c_str(), hostOf(name).c_str(), htons((uint16_t) port), 0, nullptr, question.second.context);
      }
    }
  }

public:
  DNSServiceFake() :
  _questions(),
  _advertisedNames(),
  _lastReference(0)
  {
  }

  DNSServiceErrorType connect(DNSServiceRef* connection) const override {
    *connection = reinterpret_cast<DNSServiceRef>(++_lastReference);
    return kDNSServiceErr_NoError;
  }

  DNSServiceErrorType registerService(DNSServiceRef* service, const char* name, const char* type, uint16_t port, DNSServiceRegisterReply reply, void* context) const override {
    _advertisedNames.push_back(name != nullptr ? name : "the device's name");
    return ask(service, Question{_advertisedNames.back(), 0, reply, nullptr, nullptr, nullptr, context});
  }

  DNSServiceErrorType browse(DNSServiceRef* service, const char* type, DNSServiceBrowseReply reply, void* context) const override {
    return ask(service, Question{type, 0, nullptr, reply, nullptr, nullptr, context});
  }

  DNSServiceErrorType resolve(DNSServiceRef* service, uint32_t interfaceIndex, const std::string& name, const char* type, const char* domain, DNSServiceResolveReply reply,
                              void* context) const override {
    return ask(service, Question{name, interfaceIndex, nullptr, nullptr, reply, nullptr, context});
  }

  DNSServiceErrorType getIPv4Address(DNSServiceRef* service, uint32_t interfaceIndex, const char* host, DNSServiceGetAddrInfoReply reply, void* context) const override {
    return ask(service, Question{host, interfaceIndex, nullptr, nullptr, nullptr, reply, context});
  }

  void deallocate(DNSServiceRef service) const override {
    _questions.erase(service);
  }

  const std::vector<std::string>& advertisedNames() const {
    return _advertisedNames;
  }

  size_t openQuestions() const {
    return _questions.size();
  }

  void find(const std::string& name, uint32_t interfaceIndex) const {
    tellBrowsers(kDNSServiceFlagsAdd, name, interfaceIndex);
  }

  void lose(const std::string& name, uint32_t interfaceIndex) const {
    tellBrowsers(0, name, interfaceIndex);
  }

  void resolveTo(int port, const std::string& name, uint32_t interfaceIndex) const {
    tellResolvers(name, interfaceIndex, kDNSServiceErr_NoError, port);
  }

  void resolveToNothing(const std::string& name, uint32_t interfaceIndex) const {
    tellResolvers(name, interfaceIndex, kDNSServiceErr_NoSuchRecord, 0);
  }

  void addressOnLoopback(const std::string& name, uint32_t interfaceIndex) const {
    sockaddr_in loopback     = {};
    loopback.sin_family      = AF_INET;
    loopback.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    for (const auto& question : questionsAbout(hostOf(name), interfaceIndex)) {
      question.second.addressed(question.first, kDNSServiceFlagsAdd, interfaceIndex, kDNSServiceErr_NoError, hostOf(name).c_str(), reinterpret_cast<const sockaddr*>(&loopback), 120,
                                question.second.context);
    }
  }

};


#endif

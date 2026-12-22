#ifndef HTTPRequest_hpp
#define HTTPRequest_hpp

#include "HTTPMessage.hpp"

#include <string>


class HTTPRequest {
private:
  std::string          _method;
  std::string          _target;
  HTTPMessage::Headers _headers;
  std::string          _body;

  static int hexadecimalValueOf(char digit);

public:
  HTTPRequest(const std::string& method, const std::string& target, const std::string& contentType, const std::string& body);

  explicit HTTPRequest(const HTTPMessage& message);

  const std::string& method() const;

  const std::string& target() const;

  std::string path() const;

  std::string header(const std::string& name) const;

  const std::string& body() const;

  std::string text(const std::string& host, int port) const;

};


#endif

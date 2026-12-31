#ifndef HTTPResponse_hpp
#define HTTPResponse_hpp

#include "HTTPMessage.hpp"

#include <string>


class HTTPResponse {
private:
  static const std::string EMBEDDER_POLICY;

  int                  _status;
  HTTPMessage::Headers _headers;
  std::string          _body;

public:
  HTTPResponse(int status, const std::string& contentType, const std::string& body);

  explicit HTTPResponse(const HTTPMessage& message);

  int status() const;

  std::string header(const std::string& name) const;

  const std::string& body() const;

  HTTPResponse embedding(const std::string& embedderPolicy) const;

  HTTPResponse isolated() const;

  std::string text() const;

};


#endif

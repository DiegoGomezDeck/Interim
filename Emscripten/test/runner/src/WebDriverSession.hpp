#ifndef WebDriverSession_hpp
#define WebDriverSession_hpp

#include "HTTPClient.hpp"
#include "JSON.hpp"

#include <string>


class WebDriverSession {
private:
  const HTTPClient _server;
  std::string      _id;

  JSON valueOfAsking(const HTTPRequest& request) const;

  static JSON valueOf(const HTTPResponse& response);

public:
  WebDriverSession(const HTTPClient& server, const JSON& capabilities);

  WebDriverSession(const WebDriverSession&) = delete;

  WebDriverSession& operator=(const WebDriverSession&) = delete;

  ~WebDriverSession();

  const std::string& id() const;

  JSON command(const std::string& method, const std::string& path, const JSON& body) const;

};


#endif

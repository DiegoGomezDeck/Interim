#ifndef HTTPClient_hpp
#define HTTPClient_hpp

#include "HTTPRequest.hpp"
#include "HTTPResponse.hpp"

#include <string>


class HTTPClient {
private:
  const std::string _host;
  const int         _port;

public:
  HTTPClient(const std::string& host, int port);

  HTTPResponse request(const HTTPRequest& request) const;

};


#endif

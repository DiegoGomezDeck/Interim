#ifndef HTTPClient_hpp
#define HTTPClient_hpp

#include "HTTPRequest.hpp"
#include "HTTPResponse.hpp"

#include <string>


class HTTPClient {
public:
  static const int ANSWER_TIMEOUT_MILLIS = 360000;

private:
  const std::string _host;
  const int         _port;
  const int         _answerTimeoutMillis;

public:
  HTTPClient(const std::string& host, int port, int answerTimeoutMillis = ANSWER_TIMEOUT_MILLIS);

  HTTPResponse request(const HTTPRequest& request) const;

};


#endif

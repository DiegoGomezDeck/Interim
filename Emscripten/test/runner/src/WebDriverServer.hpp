#ifndef WebDriverServer_hpp
#define WebDriverServer_hpp

#include "ChildProcess.hpp"
#include "HTTPClient.hpp"

#include <string>


class WebDriverServer {
private:
  static const int STARTUP_TIMEOUT_MILLIS = 10000;
  static const int POLL_MILLIS            = 100;

  const int    _port;
  ChildProcess _process;

public:
  WebDriverServer(const std::string& program, const ChildProcess::Environment& more);

  HTTPClient client() const;

  static int freePort();

  static void waitUntilReady(const std::string& name, const HTTPClient& server, int timeoutMillis);

};


#endif

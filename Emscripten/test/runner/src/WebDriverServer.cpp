#include "WebDriverServer.hpp"

#include "JSON.hpp"
#include "ListeningSocket.hpp"

#include <chrono>
#include <exception>
#include <stdexcept>
#include <thread>


static ChildProcess::Command withPort(const std::string& program, int port) {
  return { program, "--port=" + std::to_string(port) };
}

WebDriverServer::WebDriverServer(const std::string& program, const ChildProcess::Environment& more) :
  _port(freePort()),
  _process(withPort(program, _port), more)
{
  waitUntilReady(program, HTTPClient("127.0.0.1", _port, STARTUP_TIMEOUT_MILLIS), STARTUP_TIMEOUT_MILLIS);
}

HTTPClient WebDriverServer::client() const {
  return HTTPClient("127.0.0.1", _port);
}

int WebDriverServer::freePort() {
  return ListeningSocket().port();
}

void WebDriverServer::waitUntilReady(const std::string& name, const HTTPClient& server, int timeoutMillis) {
  const auto start = std::chrono::steady_clock::now();
  while (std::chrono::steady_clock::now() - start < std::chrono::milliseconds(timeoutMillis)) {
    try {
      if (JSON::parse(server.request(HTTPRequest("GET", "/status", "", "")).body())["value"]["ready"].asBoolean()) {
        return;
      }
    }
    catch (const std::exception&) {
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(POLL_MILLIS));
  }
  throw std::runtime_error(name + " did not start in " + std::to_string(timeoutMillis) + " ms");
}

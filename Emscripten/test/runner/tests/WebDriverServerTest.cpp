#include "doctest.h"

#include "HTTPServer.hpp"
#include "WebDriverServer.hpp"

#include <atomic>
#include <string>


TEST_CASE("WebDriverServer waits until the server's /status says it is ready") {
  std::atomic<int> asked(0);
  HTTPServer       server([&asked](const HTTPRequest&) {
    return HTTPResponse(200, "application/json", ++asked < 3 ? "{\"value\":{\"ready\":false}}" : "{\"value\":{\"ready\":true}}");
  });
  WebDriverServer::waitUntilReady("FakeDriver", HTTPClient("127.0.0.1", server.port()), 2000);
  CHECK(asked.load() == 3);
}

TEST_CASE("WebDriverServer says which driver did not start in time") {
  HTTPServer server([](const HTTPRequest&) { return HTTPResponse(200, "application/json", "{\"value\":{\"ready\":false}}"); });
  CHECK_THROWS_WITH(WebDriverServer::waitUntilReady("FakeDriver", HTTPClient("127.0.0.1", server.port()), 300), "FakeDriver did not start in 300 ms");
}

TEST_CASE("WebDriverServer gives a free port of 127.0.0.1") {
  CHECK(WebDriverServer::freePort() > 0);
}

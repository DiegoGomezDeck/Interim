#include "doctest.h"

#include "HTTPServer.hpp"
#include "JSON.hpp"
#include "WebDriverSession.hpp"

#include <mutex>
#include <string>
#include <vector>


namespace {
  class FakeWebDriver {
  private:
    std::mutex               _mutex;
    std::vector<std::string> _requests;
    HTTPServer               _server;

    HTTPResponse answer(const HTTPRequest& request) {
      {
        std::lock_guard<std::mutex> lock(_mutex);
        _requests.push_back(request.method() + " " + request.target() + " " + request.body());
      }
      if (request.target() == "/session") {
        return HTTPResponse(200, "application/json", "{\"value\":{\"sessionId\":\"s1\",\"capabilities\":{}}}");
      }
      if (request.target() == "/session/s1/element") {
        return HTTPResponse(404, "application/json", "{\"value\":{\"error\":\"no such element\",\"message\":\"Unable to locate #nothing\"}}");
      }
      return HTTPResponse(200, "application/json", "{\"value\":{\"echo\":" + (request.body().empty() ? std::string("null") : request.body()) + "}}");
    }

  public:
    FakeWebDriver() :
      _server([this](const HTTPRequest& request) { return answer(request); })
    {
    }

    HTTPClient client() const {
      return HTTPClient("127.0.0.1", _server.port());
    }

    std::vector<std::string> requests() {
      std::lock_guard<std::mutex> lock(_mutex);
      return _requests;
    }

  };
}

TEST_CASE("WebDriverSession posts its capabilities to /session, sends its commands under the session's id and answers their value") {
  FakeWebDriver webDriver;
  {
    WebDriverSession session(webDriver.client(), JSON::object({ { "browserName", "chrome" } }));
    CHECK(session.id() == "s1");
    CHECK(session.command("POST", "/url", JSON::object({ { "url", "http://127.0.0.1/" } })) == JSON::parse("{\"echo\":{\"url\":\"http://127.0.0.1/\"}}"));
    CHECK(session.command("GET", "/title", JSON()) == JSON::parse("{\"echo\":null}"));
  }
  CHECK(webDriver.requests() == std::vector<std::string>{
    "POST /session {\"capabilities\":{\"alwaysMatch\":{\"browserName\":\"chrome\"}}}",
    "POST /session/s1/url {\"url\":\"http://127.0.0.1/\"}",
    "GET /session/s1/title ",
    "DELETE /session/s1 "
  });
}

TEST_CASE("WebDriverSession throws the error and message of a command that fails") {
  FakeWebDriver    webDriver;
  WebDriverSession session(webDriver.client(), JSON::object({}));
  CHECK_THROWS_WITH(session.command("POST", "/element", JSON::object({ { "using", "css selector" }, { "value", "#nothing" } })), "no such element: Unable to locate #nothing");
}

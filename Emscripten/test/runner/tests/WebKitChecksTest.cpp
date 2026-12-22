#include "doctest.h"

#include "BrowserDriver.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "HTTPServer.hpp"
#include "JSON.hpp"
#include "Report.hpp"
#include "TemporaryFolder.hpp"
#include "WebKitChecks.hpp"

#include <memory>
#include <string>
#include <vector>


namespace {
  class FakeWebKit : public BrowserDriver {
  private:
    const JSON _recorded;
    HTTPServer _server;

    static HTTPResponse answering(const JSON& value) {
      return HTTPResponse(200, "application/json", JSON::object({ { "value", value } }).stringify());
    }

    HTTPResponse answer(const HTTPRequest& request) const {
      if (request.target() == "/session") {
        return answering(JSON::object({ { "sessionId", "s1" } }));
      }
      if (request.target() == "/session/s1/execute/sync") {
        const bool starting = request.body().find("window.interimReady === true") != std::string::npos;
        return answering(starting ? JSON(true) : _recorded);
      }
      return answering(JSON());
    }

  public:
    explicit FakeWebKit(const JSON& recorded) :
      _recorded(recorded),
      _server([this](const HTTPRequest& request) { return answer(request); })
    {
    }

    std::string missing() const override {
      return "";
    }

    void start() override {
    }

    std::unique_ptr<WebDriverSession> openSession(const SessionOptions&) const override {
      return std::make_unique<WebDriverSession>(HTTPClient("127.0.0.1", _server.port()), JSON::object({}));
    }

  };

  std::vector<std::string> verdictsWhenThePageRecorded(const JSON& recorded) {
    const TemporaryFolder    build;
    FakeWebKit               webKit(recorded);
    const BrowserTests       tests(TestBuild(build.path(), build.path()), webKit, webKit);
    const WebKitChecks       webKitChecks(tests);
    CheckList                checks;
    std::vector<std::string> verdicts;
    Report                   report([&verdicts](const std::string& line) {
      if (line.find("webkit: no page errors") != std::string::npos || line.find("compiles no JavaScript") != std::string::npos) {
        verdicts.push_back(line.substr(0, 4));
      }
    });
    webKitChecks.addTo(checks);
    checks.all()[0]->run(report);
    return verdicts;
  }
}

TEST_CASE("WebKitChecks passes a page that recorded no error and nothing compiled") {
  CHECK(verdictsWhenThePageRecorded(JSON::array({})) == std::vector<std::string>{ "PASS", "PASS" });
}

TEST_CASE("WebKitChecks fails a page that recorded something thrown or compiled") {
  CHECK(verdictsWhenThePageRecorded(JSON::array({ "boom" })) == std::vector<std::string>{ "FAIL", "FAIL" });
}

TEST_CASE("WebKitChecks fails a page that records nothing it throws or compiles") {
  CHECK(verdictsWhenThePageRecorded(JSON()) == std::vector<std::string>{ "FAIL", "FAIL" });
}

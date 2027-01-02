#include "doctest.h"

#include "BrowserDriver.hpp"
#include "HTTPServer.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "TemporaryFolder.hpp"
#include "TestSite.hpp"

#include <algorithm>
#include <filesystem>
#include <mutex>
#include <stdexcept>
#include <string>
#include <vector>


namespace {
  const std::string LANES = R"json({"cycles":[7,0],"lanes":[{"sent":["start","powerOn"],"heard":{"started":1}}]})json";

  std::string failureOfWaitingFor(const Page& page, const std::string& function) {
    try {
      page.waitForFunction(function, JSON(), 1);
      return "";
    }
    catch (const std::runtime_error& failure) {
      return failure.what();
    }
  }

  class FakeChrome : public BrowserDriver {
  private:
    std::mutex               _mutex;
    std::vector<std::string> _chosenFiles;
    bool                     _filesThereAtTheEnd;
    HTTPServer               _server;

    static HTTPResponse answering(const JSON& value) {
      return HTTPResponse(200, "application/json", JSON::object({ { "value", value } }).stringify());
    }

    static JSON evaluated(const std::string& expression) {
      if (expression == "window.interimFileChooser") {
        return JSON::object({ { "objectId", "chooser" } });
      }
      if (expression.find("interimClick.end()") != std::string::npos) {
        return JSON::object({ { "value", "true" } });
      }
      if (expression.find("interimLanes") != std::string::npos) {
        return JSON::object({ { "value", LANES } });
      }
      if (expression.find("const predicate = (() => false)") != std::string::npos) {
        return JSON::object({ { "value", JSON() } });
      }
      if (expression.find("JSON.stringify(value)") != std::string::npos) {
        return JSON::object({ { "value", R"json({"x":1,"y":1,"ready":true,"multiple":false,"accept":".dsk"})json" } });
      }
      return JSON::object({ { "value", JSON::object({ { "value", true } }) } });
    }

    JSON devTools(const std::string& command, const JSON& parameters) {
      if (command == "Runtime.evaluate") {
        return JSON::object({ { "result", evaluated(parameters["expression"].asString()) } });
      }
      if (command == "DOM.setFileInputFiles") {
        std::lock_guard<std::mutex> lock(_mutex);
        _chosenFiles.push_back(parameters["files"][0].asString());
      }
      return JSON();
    }

    HTTPResponse answer(const HTTPRequest& request) {
      if (request.target() == "/session") {
        return answering(JSON::object({ { "sessionId", "s1" } }));
      }
      if (request.target() == "/session/s1/goog/cdp/execute") {
        const JSON body = JSON::parse(request.body());
        return answering(devTools(body["cmd"].asString(), body["params"]));
      }
      if (request.method() == "DELETE") {
        std::lock_guard<std::mutex> lock(_mutex);
        _filesThereAtTheEnd = std::all_of(_chosenFiles.begin(), _chosenFiles.end(), [](const std::string& file) { return std::filesystem::exists(file); });
      }
      return answering(JSON());
    }

  public:
    FakeChrome() :
      _filesThereAtTheEnd(false),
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

    std::vector<std::string> chosenFiles() {
      std::lock_guard<std::mutex> lock(_mutex);
      return _chosenFiles;
    }

    bool filesThereAtTheEnd() {
      std::lock_guard<std::mutex> lock(_mutex);
      return _filesThereAtTheEnd;
    }

  };
}

TEST_CASE("Page hands the browser a copy of each file chosen, with its name and bytes, out of its folder, until the page closes") {
  const TemporaryFolder    computer;
  FakeChrome               chrome;
  std::vector<std::string> chosen;
  {
    const Page        page(chrome, TestBuild(computer.path(), computer.path()), Device::window(100, 100));
    const std::string games = computer.write("games.dsk", std::string("\0first\r\n", 8));
    page.chooseFile("#altoChoose0", games);
    computer.write("games.dsk", "second");
    page.chooseFile("#altoChoose1", games);
    chosen = chrome.chosenFiles();
    REQUIRE(chosen.size() == 2);
    for (const std::string& file : chosen) {
      CHECK(std::filesystem::path(file).filename() == "games.dsk");
      CHECK(file.rfind(computer.path() + "/", 0) == std::string::npos);
    }
    CHECK(TestSite::readFile(chosen[0]) == std::string("\0first\r\n", 8));
    CHECK(TestSite::readFile(chosen[1]) == "second");
  }
  CHECK(chrome.filesThereAtTheEnd());
  CHECK_FALSE(std::filesystem::exists(chosen[0]));
  CHECK_FALSE(std::filesystem::exists(chosen[1]));
}

TEST_CASE("Page tells, when a wait ends in vain, what it waited for and two looks at the cycles of each Alto and at the messages that its lanes were sent and sent back") {
  const TemporaryFolder computer;
  FakeChrome            chrome;
  const Page            page(chrome, TestBuild(computer.path(), computer.path()), Device::window(100, 100));
  const std::string     failure = failureOfWaitingFor(page, "() => false");
  CHECK(failure == "page.waitForFunction: Timeout 1ms exceeded. It waited for () => false; then the page had " + LANES + ", and later " + LANES);
}

TEST_CASE("Page says nothing of a wait that may end in vain") {
  const TemporaryFolder computer;
  FakeChrome            chrome;
  const Page            page(chrome, TestBuild(computer.path(), computer.path()), Device::window(100, 100));
  CHECK_FALSE(page.waitedForFunction("() => false", JSON(), 1));
}

#include "doctest.h"

#include "JSON.hpp"
#include "RequestLog.hpp"


namespace {
  JSON entry(const std::string& method, const std::string& url) {
    const JSON message = JSON::object({ { "message", JSON::object({ { "method", method }, { "params", JSON::object({ { "request", JSON::object({ { "url", url } }) } }) } }) } });
    return JSON::object({ { "level", "INFO" }, { "message", message.stringify() } });
  }
}

TEST_CASE("RequestLog gives the path of each request the page sent, in the order the page sent them, without the query") {
  RequestLog log;
  log.add(JSON::array({ entry("Network.requestWillBeSent", "http://127.0.0.1:8000/app/room.html?room=runs/xmsmall.json"), entry("Network.responseReceived", "http://127.0.0.1:8000/ignored"), entry("Network.requestWillBeSent", "http://127.0.0.1:8000/b") }));
  log.add(JSON::array({ entry("Network.requestWillBeSent", "http://127.0.0.1:8000/a#top") }));
  CHECK(log.paths({}) == std::vector<std::string>({ "/app/room.html", "/b", "/a" }));
}

TEST_CASE("RequestLog leaves out the requests of the page hooks and those that are not HTTP") {
  RequestLog log;
  log.add(JSON::array({ entry("Network.requestWillBeSent", "http://127.0.0.1:8000/__interim/console"), entry("Network.requestWillBeSent", "data:text/html,x"), entry("Network.requestWillBeSent", "blob:null/1234") }));
  CHECK(log.paths({}).empty());
}

TEST_CASE("RequestLog adds after the requests the page sent those the site served that the page did not send, as a worker's") {
  RequestLog log;
  log.add(JSON::array({ entry("Network.requestWillBeSent", "http://127.0.0.1:8000/room.html"), entry("Network.requestWillBeSent", "http://127.0.0.1:8000/a") }));
  CHECK(log.paths({ "/a", "/room.html", "/worker/ROM", "/a" }) == std::vector<std::string>({ "/room.html", "/a", "/worker/ROM", "/a" }));
}

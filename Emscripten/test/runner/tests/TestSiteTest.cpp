#include "doctest.h"

#include "HTTPClient.hpp"
#include "TemporaryFolder.hpp"
#include "TestSite.hpp"

#include <chrono>
#include <fstream>
#include <string>
#include <thread>
#include <vector>


namespace {
  void write(const std::string& file, const std::string& text) {
    std::ofstream(file, std::ios::binary) << text;
  }

  class Checkout {
  public:
    TemporaryFolder build;
    TemporaryFolder resources;

    Checkout() {
      build.makeFolder("app/runs");
      build.makeFolder("test");
      resources.makeFolder("restricted/contralto2/Disks");
      write(build.path() + "/app/room.html", "<html><head><title>Interim room</title></head></html>");
      write(build.path() + "/app/index.html", "launcher");
      write(build.path() + "/app/runs/games.json", "{\"name\":\"Games\"}");
      write(build.path() + "/test/display-test.js", "console.log('DONE');");
      write(resources.path() + "/restricted/contralto2/Disks/xmsmall.dsk", "pack");
      write(resources.path() + "/README.md", "readme");
    }

  };

  HTTPResponse get(const TestSite& site, const std::string& target) {
    return HTTPClient("127.0.0.1", site.port()).request(HTTPRequest("GET", target, "", ""));
  }
}

TEST_CASE("TestSite serves the page of the build under /app/, index.html for a folder, and the checkout's restricted/ under it") {
  const Checkout checkout;
  const TestSite site(checkout.build.path(), checkout.resources.path());
  CHECK(get(site, "/app/runs/games.json?x=1").body() == "{\"name\":\"Games\"}");
  CHECK(get(site, "/app/runs/games.json").header("Content-Type") == "application/octet-stream");
  CHECK(get(site, "/app/room.html").header("Content-Type") == "text/html");
  CHECK(get(site, "/app/").body() == "launcher");
  CHECK(get(site, "/app/restricted/contralto2/Disks/xmsmall.dsk").body() == "pack");
  CHECK(get(site, "/resources/README.md").body() == "readme");
  CHECK(get(site, "/app/nope.json").status() == 404);
  CHECK(get(site, "/app/runs").status() == 404);
}

TEST_CASE("TestSite isolates its pages from other origins, as serve-page.py does, with what a route answers too, but the page that a route serves with no isolation") {
  const Checkout checkout;
  TestSite       site(checkout.build.path(), checkout.resources.path());
  site.route("**/runs/other.json", Route::fulfill(200, "application/json", "{}"));
  site.route("**/app/", Route::withoutIsolation());
  for (const std::string target : { "/app/room.html", "/app/runs/other.json", "/display-test.html" }) {
    CHECK(get(site, target).header("Cross-Origin-Opener-Policy") == "same-origin");
    CHECK(get(site, target).header("Cross-Origin-Embedder-Policy") == "require-corp");
  }
  CHECK(get(site, "/app/").body() == "launcher");
  CHECK(get(site, "/app/").header("Cross-Origin-Embedder-Policy") == "unsafe-none");
}

TEST_CASE("TestSite serves no snapshots.json of the build, which serve-wasm.sh leaves there with the snapshots of the computer, so a room starts from scratch unless a test says which snapshots are saved") {
  const Checkout checkout;
  write(checkout.build.path() + "/app/snapshots.json", "[\"snapshots/xmsmall.snapshot\"]");
  TestSite site(checkout.build.path(), checkout.resources.path());
  CHECK(get(site, "/app/snapshots.json").status() == 404);
  site.route("**/app/snapshots.json", Route::fulfill(200, "application/json", "[]"));
  CHECK(get(site, "/app/snapshots.json").body() == "[]");
}

TEST_CASE("TestSite serves a test program as a page that loads its script, and the script from the build's test/") {
  const Checkout checkout;
  const TestSite site(checkout.build.path(), checkout.resources.path());
  CHECK(get(site, "/display-test.html").body() == "<!doctype html><html><head><meta charset=\"utf-8\"></head><body><script src=\"display-test.js\"></script></body></html>");
  CHECK(get(site, "/display-test.js").header("Content-Type") == "text/javascript");
  CHECK(get(site, "/display-test.js").body() == "console.log('DONE');");
}

TEST_CASE("TestSite serves room.html as webkit-room.html, a script that records what the page throws and compiles first in its head") {
  const Checkout    checkout;
  const TestSite    site(checkout.build.path(), checkout.resources.path());
  const std::string page = get(site, "/app/webkit-room.html").body();
  CHECK(page.find("<head>\n    <script>(function recordWhatThePageThrowsAndCompiles()") != std::string::npos);
  CHECK(page.find("window.interimCompiled") != std::string::npos);
  CHECK(page.find("<title>Interim room</title>") != std::string::npos);
}

TEST_CASE("TestSite serves no webkit-room.html when it cannot put its script in the head of room.html") {
  const Checkout checkout;
  write(checkout.build.path() + "/app/room.html", "<html><head lang=\"en\"><title>Interim</title></head></html>");
  const TestSite site(checkout.build.path(), checkout.resources.path());
  CHECK_THROWS(get(site, "/app/webkit-room.html"));
}

TEST_CASE("TestSite answers a request its routes match, the last one added first") {
  const Checkout checkout;
  TestSite       site(checkout.build.path(), checkout.resources.path());
  site.route("**/runs/*", Route::fulfill(200, "application/json", "{\"name\":\"Any\"}"));
  site.route("**/runs/games.json", Route::notFound());
  CHECK(get(site, "/app/runs/games.json").status() == 404);
  CHECK(get(site, "/app/runs/other.json").body() == "{\"name\":\"Any\"}");
  CHECK(get(site, "/app/runs/other.json").header("Content-Type") == "application/json");
}

TEST_CASE("TestSite logs the path of every request the page makes, and the console messages and errors the page posts, but not those posts") {
  const Checkout checkout;
  const TestSite site(checkout.build.path(), checkout.resources.path());
  get(site, "/app/runs/games.json");
  get(site, "/app/nope.dsk");
  HTTPClient("127.0.0.1", site.port()).request(HTTPRequest("POST", "/__interim/console", "application/json", "{\"type\":\"log\",\"text\":\"DONE 1\",\"args\":[\"DONE 1\"]}"));
  HTTPClient("127.0.0.1", site.port()).request(HTTPRequest("POST", "/__interim/error", "application/json", "{\"message\":\"boom\"}"));
  CHECK(site.requests() == std::vector<std::string>{ "/app/runs/games.json", "/app/nope.dsk" });
  CHECK(site.console().size() == 1);
  CHECK(site.console()[0]["text"].asString() == "DONE 1");
  CHECK(site.errors() == std::vector<std::string>{ "boom" });
}

TEST_CASE("TestSite holds a request of a held route until it lets it go, then serves it as it would") {
  const Checkout checkout;
  TestSite       site(checkout.build.path(), checkout.resources.path());
  site.route("**/runs/games.json", Route::held());
  std::string body;
  std::thread asking([&site, &body]() { body = get(site, "/app/runs/games.json").body(); });
  std::this_thread::sleep_for(std::chrono::milliseconds(100));
  CHECK(body.empty());
  site.release();
  asking.join();
  CHECK(body == "{\"name\":\"Games\"}");
}

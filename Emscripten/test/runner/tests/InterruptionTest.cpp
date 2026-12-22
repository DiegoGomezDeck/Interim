#include "doctest.h"

#include "CheckList.hpp"
#include "HTTPServer.hpp"
#include "Interruption.hpp"
#include "JSON.hpp"
#include "ParallelChecks.hpp"
#include "WebDriverSession.hpp"

#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

#include <string>
#include <vector>


namespace {
  class Interrupted {
  public:
    Interrupted() {
      Interruption::listen();
    }

    Interrupted(const Interrupted&) = delete;

    Interrupted& operator=(const Interrupted&) = delete;

    ~Interrupted() {
      Interruption::forget();
      signal(SIGTERM, SIG_DFL);
      signal(SIGINT, SIG_DFL);
    }

  };

  template<typename Action> int statusOfAProcessThat(const Action& action) {
    const pid_t process = fork();
    if (process == 0) {
      signal(SIGTERM, SIG_DFL);
      signal(SIGINT, SIG_DFL);
      action();
      _exit(Interruption::came() ? Interruption::exitStatus() : 0);
    }
    int status = 0;
    waitpid(process, &status, 0);
    return WIFEXITED(status) ? WEXITSTATUS(status) : -WTERMSIG(status);
  }
}

TEST_CASE("Interruption lets a process that gets SIGTERM or SIGINT go on to its end, whose exit status tells the signal") {
  for (const int each : { SIGTERM, SIGINT }) {
    CHECK(statusOfAProcessThat([each]() {
      Interruption::listen();
      raise(each);
    }) == 128 + each);
  }
}

TEST_CASE("Interruption lets a second signal end the process at once") {
  CHECK(statusOfAProcessThat([]() {
    Interruption::listen();
    raise(SIGTERM);
    raise(SIGTERM);
  }) == -SIGTERM);
}

TEST_CASE("ParallelChecks starts no more checks after an interruption") {
  const Interrupted        interrupted;
  std::vector<std::string> started;
  CheckList                checks;
  checks.add([&started](Report&) {
    started.push_back("first");
    raise(SIGTERM);
  });
  checks.add([&started](Report&) { started.push_back("second"); });
  ParallelChecks(1, [](const std::string&) {}).run(checks.all());
  CHECK(started == std::vector<std::string>{ "first" });
}

TEST_CASE("WebDriverSession sends no more commands after an interruption, but deletes its session") {
  const Interrupted        interrupted;
  std::vector<std::string> requests;
  HTTPServer               server([&requests](const HTTPRequest& request) {
    requests.push_back(request.method() + " " + request.target());
    return HTTPResponse(200, "application/json", "{\"value\":{\"sessionId\":\"s1\"}}");
  });
  const HTTPClient client("127.0.0.1", server.port());
  {
    const WebDriverSession session(client, JSON::object({}));
    raise(SIGTERM);
    CHECK_THROWS_WITH(session.command("GET", "/title", JSON()), "interrupted");
    CHECK_THROWS_WITH(WebDriverSession(client, JSON::object({})), "interrupted");
  }
  CHECK(requests == std::vector<std::string>{ "POST /session", "DELETE /session/s1" });
}

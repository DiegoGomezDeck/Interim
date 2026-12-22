#include "doctest.h"

#include "ChildProcess.hpp"

#include <signal.h>

#include <chrono>
#include <string>
#include <thread>


namespace {
  bool runs(const std::string& pid) {
    return kill(static_cast<pid_t>(std::stol(pid)), 0) == 0;
  }

  bool endsSoon(const std::string& pid) {
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (runs(pid) && std::chrono::steady_clock::now() < deadline) {
      std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return !runs(pid);
  }
}


TEST_CASE("ChildProcess runs a program to its end and answers its exit status and what it wrote, out and error") {
  const ChildProcess::Ended ended = ChildProcess::run({ "sh", "-c", "echo out; echo error >&2; exit 3" });
  CHECK(ended.status == 3);
  CHECK(ended.output == "out\nerror\n");
}

TEST_CASE("ChildProcess tells a program it cannot start from one that runs") {
  CHECK(ChildProcess::runs({ "true" }));
  CHECK_FALSE(ChildProcess::runs({ "false" }));
  CHECK_FALSE(ChildProcess::runs({ "no-such-program-of-interim" }));
}

TEST_CASE("ChildProcess gives a server more environment, in place of a variable of the same name") {
  ChildProcess server({ "printenv", "HOME" }, { { "HOME", "/elsewhere" } });
  CHECK(server.readLine() == "/elsewhere");
}

TEST_CASE("ChildProcess starts a server with more environment, reads the first line it writes and stops it when it ends") {
  ChildProcess server({ "sh", "-c", "echo \"$INTERIM_DISPLAY\"; exec sleep 30" }, { { "INTERIM_DISPLAY", ":99" } });
  CHECK(server.readLine() == ":99");
}

TEST_CASE("ChildProcess ends within seconds a server that ignores SIGTERM") {
  const auto start = std::chrono::steady_clock::now();
  {
    ChildProcess server({ "sh", "-c", "trap '' TERM; echo ready; while :; do sleep 1; done" }, {});
    REQUIRE(server.readLine() == "ready");
  }
  CHECK(std::chrono::steady_clock::now() - start < std::chrono::seconds(10));
}

TEST_CASE("ChildProcess ends with a server the programs the server started") {
  std::string started;
  {
    ChildProcess server({ "sh", "-c", "sleep 60 & echo $!; wait" }, {});
    started = server.readLine();
    REQUIRE(runs(started));
  }
  CHECK(endsSoon(started));
}

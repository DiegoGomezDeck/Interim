#include "doctest.h"

#include "ChildProcess.hpp"

#include <string>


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

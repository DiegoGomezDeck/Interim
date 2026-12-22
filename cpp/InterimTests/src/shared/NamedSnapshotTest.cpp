#include "doctest.h"

#include "NamedSnapshot.hpp"


TEST_CASE("NamedSnapshot keeps its label, its file, a path in the restricted resources as a run's pack, and its help") {
  const NamedSnapshot snapshot("Gateway ready", "snapshots/time-server.snapshot", "On station 101 type `SetTime`");
  CHECK(snapshot.label() == "Gateway ready");
  CHECK(snapshot.file() == "snapshots/time-server.snapshot");
  CHECK(snapshot.help() == "On station 101 type `SetTime`");
}

TEST_CASE("NamedSnapshot finds its file in the restricted resources, as a run its packs") {
  const NamedSnapshot snapshot("Gateway ready", "snapshots/time-server.snapshot", "");
  CHECK(snapshot.fileIn("/app/restricted") == "/app/restricted/snapshots/time-server.snapshot");
  CHECK(snapshot.fileIn("/app/restricted/") == "/app/restricted/snapshots/time-server.snapshot");
}

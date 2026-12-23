#include "doctest.h"

#include "SavedResourceFiles.hpp"


TEST_CASE("SavedResourceFiles are the files of restricted/ that the server lists as saved, by their paths in it") {
  const SavedResourceFiles files({"snapshots/ready.snapshot"});
  CHECK(files.exists("restricted/snapshots/ready.snapshot"));
  CHECK_FALSE(files.exists("restricted/snapshots/lost.snapshot"));
  CHECK_FALSE(files.exists("snapshots/ready.snapshot"));
}

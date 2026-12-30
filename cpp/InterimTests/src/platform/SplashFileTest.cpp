#include "doctest.h"

#include "splash/SplashFile.hpp"

#include <sstream>
#include <string>
#include <vector>


static std::string errorsOf(const std::vector<std::string>& arguments, int status) {
  std::ostringstream errors;
  CHECK(SplashFile::run(arguments, errors) == status);
  return errors.str();
}

TEST_CASE("SplashFile tells how to use it when it has not a motto, a scale from 1 to 3 and a file to write") {
  const std::string usage = "usage: splash-picture <motto.png> <scale: 1, 2 or 3> <splash.png>\n";
  CHECK(errorsOf({}, 2) == usage);
  CHECK(errorsOf({ "motto.png", "4", "splash.png" }, 2) == usage);
}

TEST_CASE("SplashFile says why it cannot paint the splash") {
  CHECK(errorsOf({ "/nowhere/motto.png", "2", "splash.png" }, 1) == "splash-picture: cannot read /nowhere/motto.png\n");
}

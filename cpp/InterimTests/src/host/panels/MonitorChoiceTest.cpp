#include "doctest.h"

#include "panels/MonitorChoice.hpp"

#include <string>
#include <vector>


static const PageSize MONITOR(1920, 1080);

TEST_CASE("MonitorChoice offers the mirror first, and then the Altos only, upright before landscape") {
  std::vector<std::string> names;
  std::vector<std::string> details;
  for (const MonitorChoice& choice : MonitorChoice::all()) {
    names.push_back(choice.name());
    details.push_back(choice.detail());
  }
  CHECK(names == std::vector<std::string>{ "Mirror", "Altos only, portrait", "Altos only, portrait", "Altos only, landscape" });
  CHECK(details == std::vector<std::string>{ "The same as this screen", "Monitor turned clockwise", "Monitor turned counterclockwise", "Monitor not turned" });
}

TEST_CASE("MonitorChoice is the mirror until another one is chosen") {
  CHECK(MonitorChoice() == MonitorChoice::all().front());
  CHECK(MonitorChoice().isMirror());
  for (size_t index = 1; index < MonitorChoice::all().size(); index++) {
    CHECK_FALSE(MonitorChoice::all()[index].isMirror());
    CHECK_FALSE(MonitorChoice::all()[index] == MonitorChoice());
  }
}

TEST_CASE("MonitorChoice turns the page against the turn of the monitor, so that it reads upright") {
  CHECK(MonitorChoice::all()[1].quarterTurns() == -1);
  CHECK(MonitorChoice::all()[2].quarterTurns() == 1);
  CHECK(MonitorChoice::all()[3].quarterTurns() == 0);
}

TEST_CASE("MonitorChoice gives a turned monitor a page as wide as the monitor is tall") {
  for (const size_t turned : { size_t(1), size_t(2) }) {
    CHECK(MonitorChoice::all()[turned].pageOn(MONITOR).width() == 1080);
    CHECK(MonitorChoice::all()[turned].pageOn(MONITOR).height() == 1920);
  }
  CHECK(MonitorChoice::all()[3].pageOn(MONITOR).width() == 1920);
  CHECK(MonitorChoice::all()[3].pageOn(MONITOR).height() == 1080);
}

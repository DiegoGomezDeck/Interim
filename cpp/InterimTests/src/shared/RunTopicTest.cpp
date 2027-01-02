#include "doctest.h"

#include "RunTopic.hpp"

#include <set>
#include <string>
#include <vector>


TEST_CASE("RunTopic has all the topics a run may say, each with a name and a title of its own") {
  const std::vector<RunTopic> topics = RunTopic::all();
  std::set<std::string>       names;
  std::set<std::string>       titles;
  for (const RunTopic& topic : topics) {
    names.insert(topic.name());
    titles.insert(topic.title());
  }
  CHECK(names.size() == topics.size());
  CHECK(titles.size() == topics.size());
}

TEST_CASE("RunTopic tells the names a run may say from the others, and lists them as a problem quotes them") {
  CHECK(RunTopic::isNamed("smalltalk"));
  CHECK(RunTopic::isNamed("games"));
  CHECK(RunTopic::isNamed("demos"));
  CHECK_FALSE(RunTopic::isNamed("chess"));
  CHECK_FALSE(RunTopic::isNamed(""));
  CHECK(RunTopic::namesQuoted() == "\"smalltalk\", \"games\", \"demos\", \"office\", \"network\", \"programming\", \"chips\", \"tests\", \"system\" or \"modern\"");
}

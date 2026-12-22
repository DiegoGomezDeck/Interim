#include "doctest.h"

#include "Report.hpp"

#include <string>
#include <vector>


TEST_CASE("Report: a passing check writes a PASS line with what it got and counts no failure") {
  std::vector<std::string> lines;
  Report                   report([&lines](const std::string& line) { lines.push_back(line); });
  report.check("app: says it is running", true, "\"Running\"");
  CHECK(lines == std::vector<std::string>{ "PASS app: says it is running (got \"Running\")" });
  CHECK(report.failures() == 0);
}

TEST_CASE("Report: a failing check writes a FAIL line with what it got and counts a failure") {
  std::vector<std::string> lines;
  Report                   report([&lines](const std::string& line) { lines.push_back(line); });
  report.check("app: no page errors", false, "[\"boom\"]");
  report.check("app: no page errors", false, "[\"bang\"]");
  CHECK(lines == std::vector<std::string>{ "FAIL app: no page errors (got [\"boom\"])", "FAIL app: no page errors (got [\"bang\"])" });
  CHECK(report.failures() == 2);
}

TEST_CASE("Report: a logged line is written as it is and counts no failure") {
  std::vector<std::string> lines;
  Report                   report([&lines](const std::string& line) { lines.push_back(line); });
  report.log("SKIP webkit: boots xmsmall.dsk");
  CHECK(lines == std::vector<std::string>{ "SKIP webkit: boots xmsmall.dsk" });
  CHECK(report.failures() == 0);
}

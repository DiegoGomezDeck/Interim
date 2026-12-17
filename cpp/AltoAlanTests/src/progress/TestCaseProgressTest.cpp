#include "doctest.h"

#include "fakes/OutputStreamSpy.hpp"
#include "progress/TestCaseProgress.hpp"


static doctest::ContextOptions optionsWriting(std::ostream& out) {
  doctest::ContextOptions options;
  options.cout = &out;
  return options;
}

static doctest::TestCaseData testCaseNamed(const char* name) {
  doctest::TestCaseData data{};
  data.m_name = name;
  return data;
}

TEST_CASE("TestCaseProgress names each test case on a line of its own as it starts, so a long run shows where it is") {
  OutputStreamSpy  out;
  TestCaseProgress progress(optionsWriting(out));
  progress.test_case_start(testCaseNamed("first"));
  progress.test_case_start(testCaseNamed("second"));
  CHECK(out.str() == "> first\n> second\n");
}

TEST_CASE("TestCaseProgress flushes the name of a test case as it starts, so it shows through a pipe before the test case ends") {
  OutputStreamSpy  out;
  TestCaseProgress progress(optionsWriting(out));
  progress.test_case_start(testCaseNamed("first"));
  CHECK(out.flushes() == 1);
}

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

static doctest::CurrentTestCaseStats statsTaking(double seconds) {
  doctest::CurrentTestCaseStats stats{};
  stats.seconds = seconds;
  return stats;
}

TEST_CASE("TestCaseProgress tells how long a test case took when it took a second or more, and stays quiet for quicker ones") {
  OutputStreamSpy  out;
  TestCaseProgress progress(optionsWriting(out));
  progress.test_case_end(statsTaking(0.99));
  progress.test_case_end(statsTaking(1.0));
  progress.test_case_end(statsTaking(52.34));
  CHECK(out.str() == "  took 1.0 s\n  took 52.3 s\n");
}

TEST_CASE("TestCaseProgress leaves the number format of the stream it shares with doctest's console reporter as it was") {
  OutputStreamSpy  out;
  TestCaseProgress progress(optionsWriting(out));
  progress.test_case_end(statsTaking(2.0));
  out << 0.25;
  CHECK(out.str() == "  took 2.0 s\n0.25");
}

#include "TestCaseProgress.hpp"

#include <iomanip>
#include <sstream>


static const double SLOW_SECONDS     = 1.0;
static const int    SECONDS_DECIMALS = 1;

static std::string secondsOf(double seconds) {
  std::ostringstream text;
  text << std::fixed << std::setprecision(SECONDS_DECIMALS) << seconds << " s";
  return text.str();
}

TestCaseProgress::TestCaseProgress(const doctest::ContextOptions& options) :
  _out(*options.cout)
{
}

void TestCaseProgress::report_query(const doctest::QueryData& data) {
  (void) data;
}

void TestCaseProgress::test_run_start() {
}

void TestCaseProgress::test_run_end(const doctest::TestRunStats& stats) {
  (void) stats;
}

void TestCaseProgress::test_case_start(const doctest::TestCaseData& data) {
  _out << "> " << data.m_name << std::endl;
}

void TestCaseProgress::test_case_reenter(const doctest::TestCaseData& data) {
  (void) data;
}

void TestCaseProgress::test_case_end(const doctest::CurrentTestCaseStats& stats) {
  if (stats.seconds >= SLOW_SECONDS) {
    _out << "  took " << secondsOf(stats.seconds) << std::endl;
  }
}

void TestCaseProgress::test_case_exception(const doctest::TestCaseException& exception) {
  (void) exception;
}

void TestCaseProgress::subcase_start(const doctest::SubcaseSignature& signature) {
  (void) signature;
}

void TestCaseProgress::subcase_end() {
}

void TestCaseProgress::log_assert(const doctest::AssertData& data) {
  (void) data;
}

void TestCaseProgress::log_message(const doctest::MessageData& data) {
  (void) data;
}

void TestCaseProgress::test_case_skipped(const doctest::TestCaseData& data) {
  (void) data;
}

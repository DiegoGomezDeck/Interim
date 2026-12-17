#include "XCTestListener.hpp"


XCTestListener::XCTestListener(const doctest::ContextOptions& options) :
_testCaseLine(0)
{
  (void) options;
}

void XCTestListener::report_query(const doctest::QueryData& data) {
  (void) data;
}

void XCTestListener::test_run_start() {
}

void XCTestListener::test_run_end(const doctest::TestRunStats& stats) {
  (void) stats;
}

void XCTestListener::test_case_start(const doctest::TestCaseData& data) {
  _testCaseFile = data.m_file.c_str();
  _testCaseLine = static_cast<int>(data.m_line);
  _testCaseName = data.m_name;
}

void XCTestListener::test_case_reenter(const doctest::TestCaseData& data) {
  (void) data;
}

void XCTestListener::test_case_end(const doctest::CurrentTestCaseStats& stats) {
  (void) stats;
}

void XCTestListener::test_case_exception(const doctest::TestCaseException& exception) {
  const std::string what = exception.is_crash ? "crashed" : "threw";
  recordXCTestFailure(_testCaseFile,
                      _testCaseLine,
                      "TEST CASE \"" + _testCaseName + "\" " + what + ": " + exception.error_string.c_str());
}

void XCTestListener::subcase_start(const doctest::SubcaseSignature& signature) {
  (void) signature;
}

void XCTestListener::subcase_end() {
}

void XCTestListener::log_assert(const doctest::AssertData& data) {
  if (!data.m_failed) {
    return;
  }
  std::string description = std::string(data.m_expr) + " is NOT correct";
  if (data.m_decomp.size() > 0) {
    description += " (values: " + std::string(data.m_decomp.c_str()) + ")";
  }
  if (data.m_threw) {
    description += " threw " + std::string(data.m_exception.c_str());
  }
  recordXCTestFailure(data.m_file, data.m_line, "TEST CASE \"" + _testCaseName + "\": " + description);
}

void XCTestListener::log_message(const doctest::MessageData& data) {
  (void) data;
}

void XCTestListener::test_case_skipped(const doctest::TestCaseData& data) {
  (void) data;
}

DOCTEST_REGISTER_LISTENER("xctest", 1, XCTestListener);

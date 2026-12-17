#include "TestCaseProgress.hpp"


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
  (void) stats;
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

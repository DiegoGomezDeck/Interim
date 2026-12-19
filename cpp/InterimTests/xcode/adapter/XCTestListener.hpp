#ifndef XCTestListener_hpp
#define XCTestListener_hpp

#include "doctest.h"

#include <string>


void recordXCTestFailure(const std::string& file,
                         const int          line,
                         const std::string& description);


class XCTestListener : public doctest::IReporter {
private:
  std::string _testCaseFile;
  int         _testCaseLine;
  std::string _testCaseName;

public:
  explicit XCTestListener(const doctest::ContextOptions& options);

  void report_query(const doctest::QueryData& data) override;
  void test_run_start() override;
  void test_run_end(const doctest::TestRunStats& stats) override;
  void test_case_start(const doctest::TestCaseData& data) override;
  void test_case_reenter(const doctest::TestCaseData& data) override;
  void test_case_end(const doctest::CurrentTestCaseStats& stats) override;
  void test_case_exception(const doctest::TestCaseException& exception) override;
  void subcase_start(const doctest::SubcaseSignature& signature) override;
  void subcase_end() override;
  void log_assert(const doctest::AssertData& data) override;
  void log_message(const doctest::MessageData& data) override;
  void test_case_skipped(const doctest::TestCaseData& data) override;
};

#endif

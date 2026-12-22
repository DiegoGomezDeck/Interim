#ifndef ProgramChecks_hpp
#define ProgramChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"

#include <string>
#include <vector>


class ProgramChecks {
private:
  static const std::vector<std::string> PROGRAM_TESTS;
  static const int                      PROGRAM_TIMEOUT_MILLIS = 10000;

  const BrowserTests& _tests;

  void runProgramTest(Report& report, const std::string& name) const;

public:
  explicit ProgramChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

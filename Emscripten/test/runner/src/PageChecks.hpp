#ifndef PageChecks_hpp
#define PageChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Report.hpp"

#include <string>


class PageChecks {
private:
  static const std::string MOVING_BUTTON;

  const BrowserTests& _tests;

  void testClickWaitsUntilTheElementStandsStill(Report& report) const;

public:
  explicit PageChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

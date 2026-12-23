#ifndef LayoutChecks_hpp
#define LayoutChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "JSON.hpp"
#include "Report.hpp"

#include <string>


class LayoutChecks {
private:
  static const std::string TOUCH_CONTROLS;

  const BrowserTests& _tests;

  void testLauncherGivesAPhoneTouchSizedControls(Report& report) const;

  void testAppLocksThePointerOnTheCanvas(Report& report) const;

  static bool touchFriendly(const JSON& controls);

public:
  explicit LayoutChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

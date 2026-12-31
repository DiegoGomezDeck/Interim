#ifndef HardwareSoundChecks_hpp
#define HardwareSoundChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>


class HardwareSoundChecks {
private:
  static const std::string ONE_ALTO;
  static const std::string NOISES;
  static constexpr int     PAUSED_MILLIS = 500;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testSoundsUntilItsSwitchSaysOtherwise(Report& report) const;

  void testFansAndMotorsHaveTheirOwnSwitch(Report& report) const;

  void testHearsTheHardwareOfEveryAltoButNotInAPause(Report& report) const;

public:
  explicit HardwareSoundChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

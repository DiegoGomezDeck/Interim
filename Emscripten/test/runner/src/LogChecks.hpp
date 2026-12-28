#ifndef LogChecks_hpp
#define LogChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>
#include <vector>


class LogChecks {
private:
  static const std::string LINE_START;
  static const std::string NO_PACKS;
  static const std::string TWO_ALTOS;
  static const std::string SLOW_FOR_TWELVE_SECONDS;
  static const int         LINES_TIMEOUT_MILLIS = 30000;

  const BrowserTests& _tests;
  const Resources     _resources;

  static std::vector<std::string> linesOf(const Page& page);

  static std::vector<std::string> linesOnce(const Page& page, const std::string& last);

  static bool holds(const std::vector<std::string>& lines, const std::string& text);

  static int countOf(const std::vector<std::string>& lines, const std::string& text);

  void testLobbyLogsTheVersion(Report& report) const;

  void testRoomLogsWhyItDoesNotStart(Report& report) const;

  void testRoomLogsItsStartAndEachAltoReady(Report& report) const;

  void testRoomLogsOnceThatItIsSlowAndThatAnAltoHalted(Report& report) const;

  void testRoomLogsTheSnapshotSavedAndTheOneRefused(Report& report) const;

public:
  explicit LogChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

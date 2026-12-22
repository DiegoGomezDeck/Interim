#ifndef SpruceChecks_hpp
#define SpruceChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>


class SpruceChecks {
private:
  static const long long   SPRUCE_TYPED_CYCLE    = 300000000;
  static const long long   SPRUCE_GONE_CYCLE     = 340000000;
  static const App::Rows   SPRUCE_BANNER_ROWS;
  static const int         SPRUCE_BANNER_POINTS  = 212;
  static const App::Rows   EXECUTIVE_HEADER_ROWS;
  static const int         SPRUCE_TIMEOUT_MILLIS = 180000;
  static const std::string SPRUCE_SHOWN;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testAppRunsSpruceWithItsTridentPack(Report& report) const;

  static JSON rowsOf(const App::Rows& rows);

  static JSON spruceShown(const App& app);

public:
  explicit SpruceChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

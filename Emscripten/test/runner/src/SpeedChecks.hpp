#ifndef SpeedChecks_hpp
#define SpeedChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"

#include <string>
#include <vector>


class SpeedChecks {
private:
  struct RealTimeRatios {
    double      lowest;
    double      highest;
    std::string pace;
  };

  static const std::string SLOW_SPEED;
  static const std::string SMALLTALKS_ROOM;
  static const double      REAL_CYCLES_PER_SECOND;
  static const int         ROOM_WARM_UP_MILLIS = 10000;
  static const int         ROOM_SPEED_MILLIS   = 10000;

  const BrowserTests&  _tests;
  const Resources      _resources;
  const RealTimeRatios _ratios;

  void testAppShowsItsSpeedInRedBelowRealTime(Report& report) const;

  void testRoomPageRunsARunAtRealTime(Report& report) const;

  void testRoomPageRunsEveryAltoAtRealTime(Report& report) const;

  void testRoomPageRunsItsCableLaneAsOne(Report& report) const;

  static std::vector<double> speedsOf(const Room& room);

  std::string ratiosRange() const;

  static RealTimeRatios realTimeRatiosOf(bool debug);

public:
  explicit SpeedChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

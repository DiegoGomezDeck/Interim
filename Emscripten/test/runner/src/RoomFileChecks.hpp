#ifndef RoomFileChecks_hpp
#define RoomFileChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "Report.hpp"
#include "Resources.hpp"

#include <string>


class RoomFileChecks {
private:
  static const std::string OPENED;
  static const std::string PHONE_LAYOUT;
  static const int         NAME_PIXELS = 120;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testCardTakesAScreenshotOfItsAlto(Report& report) const;

  void testRoomPageOpensARunAndARoomFromTheComputer(Report& report) const;

  void testRoomPageSaysWhyItDoesNotStartAFileFromTheComputer(Report& report) const;

  void testRoomPageSaysWhichAltosHaveNoPackToBoot(Report& report) const;

  void testRoomPageFitsARunInAPhone(Report& report) const;

  static bool keepsTheNameInView(const JSON& layout);

  static void openFromTheComputer(const Page& page, const std::string& file);

public:
  explicit RoomFileChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

#ifndef CableChecks_hpp
#define CableChecks_hpp

#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Room.hpp"

#include <string>


class CableChecks {
private:
  struct Line {
    int top;
    int rows;
  };

  static const Line        USER_TYPE_TEXT_LINE;
  static const Line        SERVER_TYPE_TEXT_LINE;
  static const std::string PASTE;
  static const std::string INK_OF_LINE;
  static const int         FIRST_STATION        = 0;
  static const int         SECOND_STATION       = 1;
  static const int         CABLE_TIMEOUT_MILLIS = 600000;
  static const long long   EXECUTIVE_CYCLE      = 80000000;
  static const long long   DELETED_CYCLES       = 30000000;
  static const long long   FTP_CYCLES           = 90000000;
  static const long long   CONNECTED_CYCLES     = 100000000;
  static const long long   ASKED_CYCLES         = 50000000;
  static const long long   RETRIEVED_CYCLES     = 100000000;

  const BrowserTests& _tests;

  void testRoomPageRunsTheAltosOnItsCableInThreads(Report& report) const;

  void testRoomPageRunsItsCableWithoutThreads(Report& report) const;

  void testRoomPageMovesAFileOverTheRoomsCable(Report& report) const;

  static bool runsItsCable(const Room& room, bool inThreads);

  static void focus(const Room& room, int machine);

  static void paste(const Room& room, const std::string& text);

  static void runOnFor(const Room& room, long long cycles);

  static std::string inkOf(const Room& room, int machine, const Line& line);

public:
  explicit CableChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

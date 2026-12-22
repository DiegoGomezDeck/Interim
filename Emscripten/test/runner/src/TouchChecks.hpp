#ifndef TouchChecks_hpp
#define TouchChecks_hpp

#include "App.hpp"
#include "BrowserTests.hpp"
#include "CheckList.hpp"
#include "Device.hpp"
#include "JSON.hpp"
#include "Page.hpp"
#include "Report.hpp"
#include "Resources.hpp"
#include "Room.hpp"

#include <string>


class TouchChecks {
private:
  static const Device      IPAD_LANDSCAPE;
  static const std::string TOUCH_HELP_LINES;
  static const std::string SHOWN_MOUSE_BUTTONS;
  static const std::string RECORD_MOUSE_BUTTONS_OF_THE_ALTO;
  static const std::string RECORD_TOUCHES_SENT_TO_THE_ALTOS;
  static const std::string INK_CORNER;
  static const int         DRAG_STEP_PIXELS   = 100;
  static const int         DRAG_STEPS         = 2;
  static const int         DRAG_START_PIXELS  = 200;
  static const int         DRAG_ERROR_POINTS  = 3;
  static const int         CURSOR_MOVE_MILLIS = 500;

  const BrowserTests& _tests;
  const Resources     _resources;

  void testAppShowsATouchScreenHowAFingerIsTheMouse(Report& report) const;

  void testAppTakesAFingerAsATrackpad(Report& report) const;

  void testAppShowsTheMouseButtonsOnATouchScreen(Report& report) const;

  void testAppShowsNoMouseButtonsOnTheDesktop(Report& report) const;

  void testAppHoldsAMouseButtonWhileAnotherFingerDrags(Report& report) const;

  void testRoomPageTakesAFingerAsATrackpad(Report& report) const;

  void testRoomPageGoesAStopWithEachPinch(Report& report) const;

  App openAppWithoutPROMs(const Device& device) const;

  static JSON shownMouseButtons(const Page& page);

  static bool areInReach(const JSON& buttons, const JSON& screen, const Device& device);

  static bool areInViewWithNoScrolling(const JSON& buttons, const Device& device);

  static bool areAll(bool disabled, const JSON& buttons);

  static JSON inkCorner(const Page& page, const std::string& screen);

  static int draggedTo(const JSON& screen, int stepPixels);

  static int dragStepAboveThePrompt(const JSON& screen);

  static bool isCursorAt(const JSON& ink, int place);

  static void waitForTheRoomLaidOutWithItsSpeed(const Room& room);

public:
  explicit TouchChecks(const BrowserTests& tests);

  void addTo(CheckList& checks) const;

};


#endif

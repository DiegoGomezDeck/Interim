#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoFonts.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/MouseButton.hpp"
#include "screen/ALFont.hpp"
#include "screen/ALFontFile.hpp"
#include "screen/ScreenText.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK           = !AltoIIPROMs::present() || !AltoFonts::present() || !AltoIIDisks::goodDiabloPresent("tajo.dsk");
static const long long   MAX_CYCLES             = 500000000;
static const long long   PAUSE_CYCLES           = 10000000;
static const long long   MOUSE_CYCLES           = 5000000;
static const int         MAX_PAUSES             = 50;
static const ScreenPoint BELOW_THE_WINDOWS      = { 300, 700 };
static const ScreenPoint CATALOGUE              = { 136, 111 };
static const int         MORE_CATALOGUES        = 3;
static const long long   CATALOGUES_READ_CYCLES = 100000000;
static const long long   SCREEN_PAINTED_CYCLES  = 60000000;
static const int         BESIDE_THE_EDGE        = 140;
static const int         BESIDE_THE_WINDOW      = 90;
static const int         LEFT_EDGE              = 117;
static const int         TOP_OF_THE_LIST        = 202;
static const int         END_OF_THE_LIST        = 415;
static const ScreenPoint IN_THE_LIST            = { 331, 250 };
static const ScreenPoint MENU_BEHIND            = { 310, 225 };
static const ScreenPoint MIDDLE_OF_THE_TITLE    = { 331, 82 };
static const ScreenPoint MIDDLE_OF_THE_TOP      = { 303, 5 };
static const ScreenPoint LEFT_OF_THE_TITLE      = { 160, 82 };
static const ScreenPoint TITLE_OF_THE_SMALL_BOX = { 89, 8 };
static const ScreenPoint NEW_CORNER             = { 331, 200 };
static const ScreenPoint GRAY                   = { 40, 600 };
static const ScreenPoint CREATE_SOURCE          = { 60, 608 };
static const ScreenPoint CREATE_SOURCE_AGAIN    = { 60, 592 };
static const ScreenPoint QUIT                   = { 60, 627 };
static const ScreenPoint TEXT                   = { 331, 310 };
static const ScreenPoint LOAD                   = { 311, 307 };
static const ScreenPoint STORE                  = { 311, 318 };
static const ScreenPoint FIRST_WORD             = { 111, 112 };
static const ScreenPoint FIRST_WORD_OF_THE_MEMO = { 95, 128 };

static Room tajo() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("tajo.json", runs.text("tajo.json")));
}

static bool shows(CabledRoomRun* roomRun, const ALFont& font, const std::string& text) {
  const ScreenText screen(roomRun->station(0).frameBuffer(), font);
  return screen.shows(text) || screen.showsInverse(text);
}

static void see(CabledRoomRun* roomRun, const ALFont& font, const std::string& text) {
  for (int pause = 0; pause < MAX_PAUSES && !shows(roomRun, font, text); pause++) {
    roomRun->runFor(PAUSE_CYCLES);
  }
  INFO("no \"" << text << "\" on the screen, see tajo-last.png");
  roomRun->station(0).writeScreen("tajo-last.png");
  REQUIRE(shows(roomRun, font, text));
  roomRun->runFor(PAUSE_CYCLES);
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label) {
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), label));
}

static void moveTo(CabledRoomRun* roomRun, const ScreenPoint& point) {
  roomRun->station(0).moveMouseTo(point);
  roomRun->runFor(MOUSE_CYCLES);
}

static void pointAt(CabledRoomRun* roomRun, const ScreenPoint& point) {
  moveTo(roomRun, BELOW_THE_WINDOWS);
  moveTo(roomRun, point);
}

static void click(CabledRoomRun* roomRun, MouseButton button, const ScreenPoint& point) {
  pointAt(roomRun, point);
  roomRun->station(0).press(button);
  roomRun->runFor(MOUSE_CYCLES);
  roomRun->station(0).release(button);
  roomRun->runFor(MOUSE_CYCLES);
}

static void clickQuickly(CabledRoomRun* roomRun, int times, const ScreenPoint& point) {
  pointAt(roomRun, point);
  for (int time = 0; time < times; time++) {
    roomRun->station(0).press(MouseButton::RED);
    roomRun->runFor(MOUSE_CYCLES / 2);
    roomRun->station(0).release(MouseButton::RED);
    roomRun->runFor(MOUSE_CYCLES / 2);
  }
  roomRun->runFor(PAUSE_CYCLES);
}

static void holdYellow(CabledRoomRun* roomRun, const ScreenPoint& from, const ScreenPoint& to) {
  pointAt(roomRun, from);
  roomRun->station(0).press(MouseButton::YELLOW);
  roomRun->runFor(2 * PAUSE_CYCLES);
  moveTo(roomRun, to);
  roomRun->runFor(PAUSE_CYCLES);
  roomRun->station(0).release(MouseButton::YELLOW);
  roomRun->runFor(PAUSE_CYCLES);
}

static void openScrollBar(CabledRoomRun* roomRun, int y) {
  moveTo(roomRun, { BESIDE_THE_EDGE, y });
  moveTo(roomRun, { BESIDE_THE_WINDOW, y });
  moveTo(roomRun, { LEFT_EDGE, y });
}

static void jumpAlongScrollBar(CabledRoomRun* roomRun, int y) {
  openScrollBar(roomRun, y);
  roomRun->station(0).press(MouseButton::YELLOW);
  roomRun->runFor(MOUSE_CYCLES);
  roomRun->station(0).release(MouseButton::YELLOW);
  roomRun->runFor(2 * PAUSE_CYCLES);
  moveTo(roomRun, IN_THE_LIST);
}

TEST_CASE("Tajo, in the run tajo.json, lists the PROMs of Blow, goes along the list with the bar of its left edge, brings a menu from behind another, puts its window away and back, fills the screen with it and undoes it, makes it smaller over that of the Executive, opens a file in a window, writes a memo in another and keeps it on the disk, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room      = tajo();
  const ALFont   executive = ALFontFile::read(AltoFonts::gacha12VeryThin());
  const ALFont   windows   = ALFontFile::read(AltoFonts::gacha10());
  CabledRoomRun  roomRun(room);
  CabledStation& alto      = roomRun.station(0);
  roomRun.runUntilShown(&alto, executive, "Alto Executive/", MAX_CYCLES);
  roomRun.runFor(PAUSE_CYCLES);
  command(&roomRun, room, "Start Tajo");
  see(&roomRun, windows, "PROM Blower");

  click(&roomRun, MouseButton::RED, CATALOGUE);
  see(&roomRun, windows, "HM7003");

  for (int time = 0; time < MORE_CATALOGUES; time++) {
    click(&roomRun, MouseButton::RED, CATALOGUE);
    roomRun.runFor(PAUSE_CYCLES);
  }
  roomRun.runFor(CATALOGUES_READ_CYCLES);
  REQUIRE(shows(&roomRun, windows, "F93427"));
  jumpAlongScrollBar(&roomRun, END_OF_THE_LIST);
  CHECK_FALSE(shows(&roomRun, windows, "F93427"));
  alto.writeScreen("tajo-scroll-bar.png");
  jumpAlongScrollBar(&roomRun, TOP_OF_THE_LIST);
  CHECK(shows(&roomRun, windows, "F93427"));

  pointAt(&roomRun, IN_THE_LIST);
  alto.press(MouseButton::YELLOW);
  see(&roomRun, windows, "Norm..Insert");
  moveTo(&roomRun, MENU_BEHIND);
  alto.press(MouseButton::RED);
  roomRun.runFor(MOUSE_CYCLES);
  alto.release(MouseButton::RED);
  see(&roomRun, windows, "Deactivate");
  CHECK_FALSE(shows(&roomRun, windows, "Norm..Insert"));
  moveTo(&roomRun, BELOW_THE_WINDOWS);
  alto.release(MouseButton::YELLOW);
  roomRun.runFor(PAUSE_CYCLES);

  click(&roomRun, MouseButton::BLUE, MIDDLE_OF_THE_TITLE);
  see(&roomRun, windows, "27-Oct-80");
  CHECK_FALSE(shows(&roomRun, windows, "HM7003"));
  click(&roomRun, MouseButton::BLUE, TITLE_OF_THE_SMALL_BOX);
  see(&roomRun, windows, "HM7003");

  CHECK_FALSE(shows(&roomRun, windows, "}"));
  click(&roomRun, MouseButton::RED, MIDDLE_OF_THE_TITLE);
  see(&roomRun, windows, "}");
  click(&roomRun, MouseButton::RED, MIDDLE_OF_THE_TOP);
  roomRun.runFor(SCREEN_PAINTED_CYCLES);
  CHECK_FALSE(shows(&roomRun, windows, "}"));

  holdYellow(&roomRun, LEFT_OF_THE_TITLE, NEW_CORNER);
  see(&roomRun, windows, "27-Oct-80");
  CHECK(shows(&roomRun, windows, "HM7003"));
  alto.writeScreen("tajo-two-windows.png");

  holdYellow(&roomRun, GRAY, CREATE_SOURCE);
  see(&roomRun, windows, "Empty Window");
  click(&roomRun, MouseButton::RED, TEXT);
  alto.type("Prom.specs");
  see(&roomRun, windows, "Prom.specs");
  clickQuickly(&roomRun, 3, FIRST_WORD);
  holdYellow(&roomRun, TEXT, LOAD);
  see(&roomRun, windows, "File: Prom.specs");

  holdYellow(&roomRun, GRAY, CREATE_SOURCE_AGAIN);
  see(&roomRun, windows, "Empty Window");
  click(&roomRun, MouseButton::RED, TEXT);
  command(&roomRun, room, "Name the memo");
  command(&roomRun, room, "Write the memo");
  see(&roomRun, windows, "of its own.");
  clickQuickly(&roomRun, 2, FIRST_WORD_OF_THE_MEMO);
  holdYellow(&roomRun, TEXT, STORE);
  see(&roomRun, windows, "Memo (New File)");
  click(&roomRun, MouseButton::RED, TEXT);
  see(&roomRun, windows, "File: Memo");
  alto.writeScreen("tajo-memo.png");

  holdYellow(&roomRun, GRAY, QUIT);
  see(&roomRun, executive, "Alto Executive/");
  command(&roomRun, room, "Read the memo");
  see(&roomRun, executive, "Written on an Alto");
}

TEST_SUITE_END();

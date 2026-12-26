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
static const ScreenPoint CATALOGUE              = { 105, 163 };
static const ScreenPoint MIDDLE_OF_THE_TITLE    = { 300, 133 };
static const ScreenPoint LEFT_OF_THE_TITLE      = { 130, 133 };
static const ScreenPoint TITLE_OF_THE_SMALL_BOX = { 122, 136 };
static const ScreenPoint NEW_CORNER             = { 300, 250 };
static const ScreenPoint GRAY                   = { 40, 300 };
static const ScreenPoint CREATE_SOURCE          = { 60, 308 };
static const ScreenPoint CREATE_SOURCE_AGAIN    = { 60, 292 };
static const ScreenPoint QUIT                   = { 60, 327 };
static const ScreenPoint TEXT                   = { 300, 350 };
static const ScreenPoint LOAD                   = { 280, 347 };
static const ScreenPoint STORE                  = { 280, 358 };
static const ScreenPoint FIRST_WORD             = { 80, 149 };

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

TEST_CASE("Tajo, in the run tajo.json, lists the PROMs of Blow, puts its window away and back, makes it smaller over that of the Executive, opens a file in a window, writes a memo in another and keeps it on the disk, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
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

  click(&roomRun, MouseButton::BLUE, MIDDLE_OF_THE_TITLE);
  see(&roomRun, windows, "27-Oct-80");
  CHECK_FALSE(shows(&roomRun, windows, "HM7003"));
  click(&roomRun, MouseButton::BLUE, TITLE_OF_THE_SMALL_BOX);
  see(&roomRun, windows, "HM7003");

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
  clickQuickly(&roomRun, 2, FIRST_WORD);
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

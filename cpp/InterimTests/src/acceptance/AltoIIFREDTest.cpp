#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"

#include <algorithm>
#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool        WITHOUT_PACK      = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("fred.dsk");
static const long long   BOOT_CYCLES       = 60000000;
static const long long   PROGRAM_CYCLES    = 100000000;
static const long long   BRAVO_CYCLES      = 330000000;
static const long long   MENU_CYCLES       = 25000000;
static const long long   SIDE_CYCLES       = 10000000;
static const long long   CLICK_CYCLES      = 2000000;
static const int         HEIGHT            = 26;
static const int         WIDTH             = 26;
static const int         COLUMN_DOTS       = 16;
static const size_t      FONT_HEADER_WORDS = 2;
static const ScreenPoint NEW_CURVE         = { 300, 300 };
static const ScreenPoint FONT              = { 352, 748 };
static const ScreenPoint GET_SF_FILE       = { 125, 651 };
static const ScreenPoint DEFINE_AND_WRITE  = { 380, 651 };
static const ScreenPoint LEFT_AND_RIGHT    = { 258, 651 };
static const ScreenPoint TOP_AND_BOTTOM    = { 383, 651 };
static const ScreenPoint WIDTH_AND_HEIGHT  = { 125, 651 };
static const ScreenPoint OK                = { 545, 651 };
static const ScreenPoint MAIN_MENU         = { 125, 700 };
static const ScreenPoint QUIT              = { 540, 700 };
static const ScreenPoint LETTER_IN_BRAVO   = { 52, 119 };
static const ScreenArea  FIRST_LINE        = { 44, 111, 40, 30 };

static Room fred() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("fred.json", runs.text("fred.json")));
}

static void type(CabledRoomRun* roomRun, const std::string& text, long long cycles) {
  roomRun->station(0).type(text);
  roomRun->runFor(cycles);
}

static void command(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  type(roomRun, WebRooms::typedBy(room.machine(0), label), cycles);
}

static void press(CabledRoomRun* roomRun, const ScreenPoint& point, MouseButton button) {
  CabledStation& alto = roomRun->station(0);
  alto.moveMouseTo(point);
  roomRun->runFor(CLICK_CYCLES);
  alto.press(button);
  roomRun->runFor(CLICK_CYCLES);
  alto.release(button);
  roomRun->runFor(CLICK_CYCLES);
}

static void choose(CabledRoomRun* roomRun, const ScreenPoint& entry) {
  press(roomRun, entry, MouseButton::RED);
  roomRun->runFor(MENU_CYCLES);
}

static void drawLine(CabledRoomRun* roomRun, const ScreenPoint& from, const ScreenPoint& to) {
  press(roomRun, NEW_CURVE, MouseButton::BLUE);
  press(roomRun, from, MouseButton::RED);
  press(roomRun, to, MouseButton::RED);
  press(roomRun, NEW_CURVE, MouseButton::BLUE);
  roomRun->runFor(MENU_CYCLES);
}

static void drawCurve(CabledRoomRun* roomRun, const ScreenPoint& from, const std::vector<ScreenPoint>& through, const ScreenPoint& to) {
  press(roomRun, NEW_CURVE, MouseButton::BLUE);
  press(roomRun, from, MouseButton::YELLOW);
  for (const ScreenPoint& knot : through) {
    press(roomRun, knot, MouseButton::RED);
  }
  press(roomRun, to, MouseButton::YELLOW);
  press(roomRun, NEW_CURVE, MouseButton::BLUE);
  roomRun->runFor(MENU_CYCLES);
}

static void drawTheLetterD(CabledRoomRun* roomRun) {
  drawLine(roomRun, { 160, 540 }, { 160, 180 });
  drawCurve(roomRun, { 160, 180 }, { { 280, 190 }, { 420, 260 }, { 460, 360 }, { 420, 460 }, { 280, 530 } }, { 160, 540 });
  drawLine(roomRun, { 240, 500 }, { 240, 220 });
  drawCurve(roomRun, { 240, 220 }, { { 310, 235 }, { 370, 290 }, { 385, 360 }, { 370, 430 }, { 310, 485 } }, { 240, 500 });
}

static void openTheFontFile(CabledRoomRun* roomRun) {
  choose(roomRun, FONT);
  choose(roomRun, GET_SF_FILE);
  type(roomRun, "LETTER.SF\r", MENU_CYCLES);
  type(roomRun, "Y", MENU_CYCLES);
}

static void setSides(CabledRoomRun* roomRun, const ScreenPoint& first, const ScreenPoint& second) {
  press(roomRun, first, MouseButton::RED);
  roomRun->runFor(SIDE_CYCLES);
  press(roomRun, second, MouseButton::YELLOW);
  roomRun->runFor(SIDE_CYCLES);
}

static void setTheSidesOfTheLetter(CabledRoomRun* roomRun) {
  choose(roomRun, DEFINE_AND_WRITE);
  choose(roomRun, LEFT_AND_RIGHT);
  setSides(roomRun, { 130, 360 }, { 490, 360 });
  choose(roomRun, TOP_AND_BOTTOM);
  setSides(roomRun, { 300, 180 }, { 300, 540 });
  choose(roomRun, OK);
}

static void setTheSizeOfTheSquare(CabledRoomRun* roomRun) {
  choose(roomRun, WIDTH_AND_HEIGHT);
  type(roomRun, "500\r", MENU_CYCLES);
  type(roomRun, "500\r", MENU_CYCLES);
  choose(roomRun, OK);
}

static void nameTheLetter(CabledRoomRun* roomRun) {
  type(roomRun, "F", MENU_CYCLES);
  type(roomRun, "LETTER\r", MENU_CYCLES);
  type(roomRun, "\r", MENU_CYCLES);
  type(roomRun, "D", MENU_CYCLES);
}

static void leaveFRED(CabledRoomRun* roomRun) {
  choose(roomRun, MAIN_MENU);
  choose(roomRun, QUIT);
  type(roomRun, "Y", MENU_CYCLES);
  type(roomRun, "\r", BOOT_CYCLES);
}

static void writeTheLetterInItsFont(CabledRoomRun* roomRun) {
  type(roomRun, "iDiego", MENU_CYCLES);
  InputPacer* pacer = roomRun->station(0).session()->input()->pacer();
  pacer->keyDown(AltoKey::ESC);
  roomRun->runFor(CLICK_CYCLES);
  pacer->keyUp(AltoKey::ESC);
  roomRun->runFor(MENU_CYCLES);
  choose(roomRun, LETTER_IN_BRAVO);
  type(roomRun, "l2", MENU_CYCLES);
}

static int widthOf(const std::vector<unsigned short>& font, size_t character) {
  const size_t         pointer      = FONT_HEADER_WORDS + character;
  const unsigned short widthOrExtra = font.at(pointer + font.at(pointer));
  const int            half         = widthOrExtra / 2;
  return widthOrExtra % 2 == 1 ? half : COLUMN_DOTS + widthOf(font, (size_t) half);
}

static int tallestStroke(CabledRoomRun* roomRun, const ScreenArea& area) {
  const std::string ink     = roomRun->station(0).ink(area);
  int               tallest = 0;
  for (int x = 0; x < area.width; x++) {
    int stroke = 0;
    for (int y = 0; y < area.height; y++) {
      stroke  = ink[(size_t) (y * area.width + x)] == '#' ? stroke + 1 : 0;
      tallest = std::max(tallest, stroke);
    }
  }
  return tallest;
}

TEST_CASE("A letter drawn in FRED, as the help of fred.json says, becomes with the commands of the run for PrePress a font whose D is 26 dots high and 26 wide, and Bravo writes with it" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = fred();
  CabledRoomRun roomRun(room);
  roomRun.runFor(BOOT_CYCLES);
  command(&roomRun, room, "Start FRED", BOOT_CYCLES);
  drawTheLetterD(&roomRun);
  openTheFontFile(&roomRun);
  setTheSidesOfTheLetter(&roomRun);
  setTheSizeOfTheSquare(&roomRun);
  nameTheLetter(&roomRun);
  leaveFRED(&roomRun);
  command(&roomRun, room, "Read the curves", PROGRAM_CYCLES);
  command(&roomRun, room, "Turn them into dots", PROGRAM_CYCLES);
  command(&roomRun, room, "Make the font", PROGRAM_CYCLES);
  const std::vector<unsigned short> font = PackFileWords::of(roomRun.station(0).pack(), "LETTER36.AL");
  REQUIRE_FALSE(font.empty());
  CHECK(font.front() == HEIGHT);
  CHECK(widthOf(font, 'D') == WIDTH);
  command(&roomRun, room, "Write with it", BRAVO_CYCLES);
  writeTheLetterInItsFont(&roomRun);
  roomRun.station(0).writeScreen("fred-bravo.png");
  CHECK(tallestStroke(&roomRun, FIRST_LINE) >= HEIGHT);
}

TEST_SUITE_END();

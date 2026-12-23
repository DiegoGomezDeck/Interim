#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/ScreenArea.hpp"
#include "acceptance/ScreenPoint.hpp"
#include "acceptance/WebRooms.hpp"
#include "input/AltoKey.hpp"
#include "input/MouseButton.hpp"

#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_ROOM_PACKS   = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("xmst76.dsk44") || !AltoIIDisks::goodDiabloPresent("st76.dsk");
static const bool      LONG_SKIPPED         = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const long long EXECUTIVE_CYCLE      = 70000000;
static const long long SMALLTALK_CYCLE      = 240000000;
static const long long MOUSE_CYCLES         = 15000000;
static const long long CLICK_CYCLES         = 25000000;
static const long long KEY_CYCLES           = 2000000;
static const long long SELECT_CYCLES        = 40000000;
static const long long MENU_CYCLES          = 40000000;
static const long long LINE_CYCLES          = 60000000;
static const long long FETCH_CYCLES         = 420000000;
static const long long SHOW_CYCLES          = 400000000;
static const int       PICTURE_HEADER_WORDS = 3;
static const int       SCREEN_TOP           = 2;
static const int       CURSOR_ROWS          = 16;

static const ScreenPoint CLASSES_PANE = { 300, 380 };

static void clickOnTheClassesPane(CabledRoomRun* roomRun, CabledStation* smalltalk) {
  smalltalk->moveMouseTo(CLASSES_PANE);
  roomRun->runFor(MOUSE_CYCLES);
  smalltalk->click(MouseButton::RED);
  roomRun->runFor(CLICK_CYCLES);
}

static void typeLine(CabledRoomRun* roomRun, CabledStation* smalltalk, const std::string& line) {
  smalltalk->type(line);
  roomRun->runFor(LINE_CYCLES);
}

static void doIt(CabledRoomRun* roomRun, CabledStation* smalltalk) {
  smalltalk->session()->input()->pacer()->keyDown(AltoKey::ESC);
  roomRun->runFor(KEY_CYCLES);
  smalltalk->session()->input()->pacer()->keyUp(AltoKey::ESC);
  roomRun->runFor(SELECT_CYCLES);
  smalltalk->press(MouseButton::YELLOW);
  roomRun->runFor(MENU_CYCLES);
  smalltalk->release(MouseButton::YELLOW);
}

static std::string inkBelowTheCursor(const std::vector<unsigned short>& picture) {
  const int   width    = picture[0];
  const int   height   = picture[1];
  const int   rowWords = (width + 15) / 16;
  std::string ink;
  for (int y = CURSOR_ROWS; y < height; y++) {
    for (int x = 0; x < width; x++) {
      const int word = picture[(size_t) (PICTURE_HEADER_WORDS + y * rowWords + x / 16)];
      ink += (word >> (15 - x % 16)) & 1 ? '#' : '.';
    }
  }
  return ink;
}

TEST_CASE("The web's network-smalltalk-ftp room puts Smalltalk-76 on xmst76.dsk44 and an FTP server on st76.dsk on the room's cable as stations 101 and 102: FtpDirectory, asked by a doit on 101 to retrieve elf.pic from 102#, saves Smalltalk, has Ftp fetch the file over the cable and resumes Smalltalk, and 101 has it, word for word; then BitRect new filin: 'elf'; show. draws it, ink for ink; written to build/InterimTests/network-smalltalk-ftp-101.png and network-smalltalk-ftp-102.png (Smalltalk-76, FtpDirectory, UserView quitThen:)" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room     room = WebRooms::twoStationsOnTheCable("network-smalltalk-ftp.json");
  CabledRoomRun  roomRun(room);
  CabledStation& smalltalk = roomRun.station(0);
  CabledStation& server    = roomRun.station(1);
  CHECK(PackFileWords::of(smalltalk.pack(), "elf.pic").empty());
  roomRun.runUntil(EXECUTIVE_CYCLE);
  smalltalk.type(WebRooms::typedBy(room.machine(0), "Start Smalltalk-76"));
  server.type(WebRooms::typedBy(room.machine(1), "Start the server"));
  roomRun.runUntil(SMALLTALK_CYCLE);
  clickOnTheClassesPane(&roomRun, &smalltalk);
  clickOnTheClassesPane(&roomRun, &smalltalk);
  typeLine(&roomRun, &smalltalk, "\r" + WebRooms::typedBy(room.machine(0), "Name the server"));
  typeLine(&roomRun, &smalltalk, WebRooms::typedBy(room.machine(0), "Name the picture"));
  typeLine(&roomRun, &smalltalk, WebRooms::typedBy(room.machine(0), "Come back to Smalltalk"));
  doIt(&roomRun, &smalltalk);
  roomRun.runFor(FETCH_CYCLES);
  const std::vector<unsigned short> picture = PackFileWords::of(smalltalk.pack(), "elf.pic");
  smalltalk.writeScreen("network-smalltalk-ftp-101.png");
  const std::string                 serverScreen = server.writeScreen("network-smalltalk-ftp-102.png");
  INFO(serverScreen);
  REQUIRE(picture.size() == 5728);
  CHECK(picture == PackFileWords::of(server.pack(), "elf.pic"));
  clickOnTheClassesPane(&roomRun, &smalltalk);
  typeLine(&roomRun, &smalltalk, WebRooms::typedBy(room.machine(0), "Show the picture"));
  doIt(&roomRun, &smalltalk);
  roomRun.runFor(SHOW_CYCLES);
  const std::string smalltalkScreen = smalltalk.writeScreen("network-smalltalk-ftp-101.png");
  INFO(smalltalkScreen);
  CHECK(smalltalk.ink({ 0, SCREEN_TOP + CURSOR_ROWS, picture[0], picture[1] - CURSOR_ROWS }) == inkBelowTheCursor(picture));
}

TEST_SUITE_END();

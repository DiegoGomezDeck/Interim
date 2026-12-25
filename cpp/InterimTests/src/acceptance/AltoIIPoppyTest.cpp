#include "doctest.h"

#include "Room.hpp"
#include "RunJSON.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PoppyUser.hpp"
#include "acceptance/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"

#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_PACK = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("poppy.dsk");
static const long long BOOT_CYCLES  = 60000000;
static const long long START_CYCLES = 125000000;

static Room poppy() {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  return Room(RunJSON::read("poppy.json", runs.text("poppy.json")));
}

static void openTheNet(CabledRoomRun* roomRun, PoppyUser* reader, const Room& room) {
  roomRun->runFor(BOOT_CYCLES);
  roomRun->station(0).type(WebRooms::typedBy(room.machine(0), "Poppy"));
  roomRun->runFor(START_CYCLES);
  reader->click(PoppyUser::GET, PoppyUser::PROMPT_CYCLES);
  reader->answer("Documentation.Root", PoppyUser::PAGE_CYCLES);
}

TEST_CASE("Poppy, in the run poppy.json, goes from the net of documents to its own document and to how to get it by clicking two links, and Back returns through both, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = poppy();
  CabledRoomRun roomRun(room);
  PoppyUser     reader(&roomRun, &roomRun.station(0));
  openTheNet(&roomRun, &reader, room);
  const std::string net      = reader.page();
  const std::string document = reader.pageAt(PoppyUser::POPPY, PoppyUser::PAGE_CYCLES);
  const std::string howTo    = reader.pageAt(PoppyUser::HOW_TO_GET_STARTED, PoppyUser::PAGE_CYCLES);
  roomRun.station(0).writeScreen("poppy-how-to.png");
  CHECK(document != net);
  CHECK(howTo != document);
  CHECK(reader.pageAt(PoppyUser::BACK, PoppyUser::PAGE_CYCLES) == document);
  CHECK(reader.pageAt(PoppyUser::BACK, PoppyUser::PAGE_CYCLES) == net);
}

TEST_CASE("Poppy, in the run poppy.json, turns Fonts bold once it is defined as here, in Directories, and Fonts then opens Directories, as its help says" * doctest::skip(WITHOUT_PACK || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = poppy();
  CabledRoomRun roomRun(room);
  PoppyUser     reader(&roomRun, &roomRun.station(0));
  openTheNet(&roomRun, &reader, room);
  const long long undefined = reader.blackDotsOfFonts();
  reader.click(PoppyUser::DEFINE, PoppyUser::PROMPT_CYCLES);
  reader.answer("Fonts", PoppyUser::PAGE_CYCLES);
  reader.click(PoppyUser::DIRECTORIES, PoppyUser::PAGE_CYCLES);
  const std::string directories = reader.pageAt(PoppyUser::AS_HERE, PoppyUser::PAGE_CYCLES);
  reader.click(PoppyUser::BACK, PoppyUser::PAGE_CYCLES);
  roomRun.station(0).writeScreen("poppy-new-link.png");
  CHECK(reader.blackDotsOfFonts() > undefined);
  CHECK(reader.page() != directories);
  CHECK(reader.pageAt(PoppyUser::FONTS, PoppyUser::PAGE_CYCLES) == directories);
}

TEST_SUITE_END();

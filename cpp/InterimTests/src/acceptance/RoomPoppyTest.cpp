#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/GatewayOperator.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/PoppyUser.hpp"
#include "acceptance/WebRooms.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_ROOM_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::goodDiabloPresent("poppy.dsk") || !AltoIIDisks::goodDiabloPresent("gateway.dsk44") || !AltoIIDisks::goodDiabloPresent("IFS.dsk") || !AltoIIDisks::tridentPresent("ivy.dsk300");
static const long long ANSWER_CYCLES      = 30000000;
static const long long EXECUTIVE_CYCLES   = 50000000;
static const long long START_CYCLES       = 130000000;
static const long long NET_CYCLES         = 300000000;
static const long long DOCUMENT_CYCLES    = 200000000;
static const long long QUIT_CYCLES        = 60000000;
static const long long STORE_CYCLES       = 200000000;
static const int       GATEWAY            = 0;
static const int       IVY                = 1;
static const int       ALAN               = 2;
static const int       ADELE              = 3;

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/network-poppy.snapshot";
}

static std::string typedBy(const Room& room, int machine, const std::string& label) {
  return WebRooms::typedBy(room.machine(machine), label);
}

static void typeAtBoth(CabledRoomRun* roomRun, const Room& room, const std::string& label, long long cycles) {
  roomRun->station(ALAN).type(typedBy(room, ALAN, label));
  roomRun->station(ADELE).type(typedBy(room, ADELE, label));
  roomRun->runFor(cycles);
}

static void startTheServers(CabledRoomRun* roomRun, const Room& room) {
  CabledStation&  ivy = roomRun->station(IVY);
  GatewayOperator gatewayOperator(roomRun, &roomRun->station(GATEWAY));
  gatewayOperator.installTheOS();
  ivy.type(typedBy(room, IVY, "Set the date"));
  roomRun->runFor(ANSWER_CYCLES);
  ivy.type(typedBy(room, IVY, "A date near 1984"));
  roomRun->runFor(ANSWER_CYCLES);
  ivy.type(typedBy(room, IVY, "Time zone"));
  roomRun->runFor(EXECUTIVE_CYCLES);
  ivy.type(typedBy(room, IVY, "Start IFS"));
  gatewayOperator.runTheGateway();
}

static void startPoppy(CabledRoomRun* roomRun, const Room& room) {
  typeAtBoth(roomRun, room, "Sign in", ANSWER_CYCLES);
  typeAtBoth(roomRun, room, "User name", ANSWER_CYCLES);
  typeAtBoth(roomRun, room, "Password", EXECUTIVE_CYCLES);
  typeAtBoth(roomRun, room, "Start Poppy", START_CYCLES);
}

static void signInToIvy(CabledRoomRun* roomRun, PoppyUser* alan, PoppyUser* adele, const Room& room) {
  alan->click(PoppyUser::LOGIN, PoppyUser::PROMPT_CYCLES);
  adele->click(PoppyUser::LOGIN, PoppyUser::PROMPT_CYCLES);
  roomRun->station(ALAN).type("\r");
  roomRun->station(ADELE).type("\r");
  roomRun->runFor(PoppyUser::PROMPT_CYCLES);
  typeAtBoth(roomRun, room, "Password", ANSWER_CYCLES);
}

static void shareALink(CabledRoomRun* roomRun, PoppyUser* alan, PoppyUser* adele, const Room& room) {
  const std::string net       = alan->pageAt(PoppyUser::INFO_COMMAND, NET_CYCLES);
  const long long   undefined = alan->blackDotsOfFonts();
  const std::string document  = alan->pageAt(PoppyUser::POPPY, DOCUMENT_CYCLES);
  const std::string howTo     = alan->pageAt(PoppyUser::HOW_TO_GET_STARTED, DOCUMENT_CYCLES);
  CHECK(document != net);
  CHECK(howTo != document);
  CHECK(PackFileWords::bytesOf(roomRun->station(ALAN).pack(), "ivypoppyHowToBeA.PoppyUser$").find("This is file [Ivy]<Poppy>HowToBeA.PoppyUser.") != std::string::npos);
  CHECK(alan->pageAt(PoppyUser::BACK, DOCUMENT_CYCLES) == document);
  CHECK(alan->pageAt(PoppyUser::BACK, DOCUMENT_CYCLES) == net);

  alan->click(PoppyUser::DEFINE, PoppyUser::PROMPT_CYCLES);
  alan->answer("Fonts", PoppyUser::PAGE_CYCLES);
  alan->click(PoppyUser::DIRECTORIES, PoppyUser::PAGE_CYCLES);
  const std::string directories = alan->pageAt(PoppyUser::AS_HERE, DOCUMENT_CYCLES);
  alan->click(PoppyUser::QUIT, QUIT_CYCLES);
  roomRun->station(ALAN).type(typedBy(room, ALAN, "Share the link"));
  roomRun->runFor(STORE_CYCLES);
  roomRun->station(ALAN).writeScreen("network-poppy-101.png");

  adele->click(PoppyUser::INFO_COMMAND, NET_CYCLES);
  roomRun->station(ADELE).writeScreen("network-poppy-102.png");
  CHECK(PackFileWords::bytesOf(roomRun->station(ADELE).pack(), "IvyPoppyDocumentation.Root$+").find("Fonts\r") != std::string::npos);
  CHECK(adele->blackDotsOfFonts() > undefined);
  CHECK(adele->pageAt(PoppyUser::FONTS, DOCUMENT_CYCLES) == directories);
}

TEST_CASE("The web's network-poppy room, with the commands it gives each Alto, serves the net of documents of Poppy from the IFS file server Ivy: Alan opens it with Info, follows two links to other files of Ivy, defines Fonts as here, in Directories, and stores his index on Ivy, and Adele, who opens the net later, gets that index, sees Fonts bold and goes by it to Directories; written to build/InterimTests/network-poppy-101.png and network-poppy-102.png" * doctest::skip(WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::room("network-poppy.json");
  CabledRoomRun roomRun(room);
  PoppyUser     alan(&roomRun, &roomRun.station(ALAN));
  PoppyUser     adele(&roomRun, &roomRun.station(ADELE));
  startTheServers(&roomRun, room);
  startPoppy(&roomRun, room);
  signInToIvy(&roomRun, &alan, &adele, room);
  shareALink(&roomRun, &alan, &adele, room);
}

TEST_CASE("The network-poppy room opened from its snapshot, with Ivy serving and Poppy open for Alan and Adele, needs only Info: Alan adds and shares a link, and Adele finds it" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room    room = WebRooms::room("network-poppy.json");
  CabledRoomRun roomRun(room, RoomSnapshot(snapshotPath()));
  PoppyUser     alan(&roomRun, &roomRun.station(ALAN));
  PoppyUser     adele(&roomRun, &roomRun.station(ADELE));
  shareALink(&roomRun, &alan, &adele, room);
}

TEST_SUITE_END();

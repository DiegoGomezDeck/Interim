#include "doctest.h"

#include "Room.hpp"
#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/GatewayOperator.hpp"
#include "acceptance/InterimResources.hpp"
#include "acceptance/LaurelUser.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "demos/WebRooms.hpp"
#include "files/PackFileWords.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <string>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_ROOM_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::present("nonprog.dsk") || !AltoIIDisks::goodDiabloPresent("gateway.dsk44") || !AltoIIDisks::goodDiabloPresent("IFS.dsk") || !AltoIIDisks::tridentPresent("ivy.dsk300");
static const bool      LONG_SKIPPED       = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const long long ANSWER_CYCLES      = 30000000;
static const long long EXECUTIVE_CYCLES   = 50000000;
static const long long LAUREL_CYCLES      = 540000000;

static std::string snapshotPath() {
  return InterimResources::folder() + "/restricted/snapshots/network-mail.snapshot";
}

static void sendAndReadALetter(CabledRoomRun* roomRun) {
  CabledStation& gateway    = roomRun->station(0);
  CabledStation& ivy        = roomRun->station(1);
  CabledStation& alansAlto  = roomRun->station(2);
  CabledStation& adelesAlto = roomRun->station(3);
  LaurelUser     alan(roomRun, &alansAlto);
  LaurelUser     adele(roomRun, &adelesAlto);
  alan.deliver("Lunch", "Adele", "Hello Adele, this is Alan.");
  adele.readNewMail();
  const std::string gatewayScreen = gateway.writeScreen("network-mail-gateway.png");
  const std::string ivyScreen     = ivy.writeScreen("network-mail-ivy.png");
  const std::string alanScreen    = alansAlto.writeScreen("network-mail-101.png");
  const std::string adeleScreen   = adelesAlto.writeScreen("network-mail-102.png");
  INFO(gatewayScreen);
  INFO(ivyScreen);
  INFO(alanScreen);
  INFO(adeleScreen);
  const std::string mail = PackFileWords::bytesOf(adelesAlto.pack(), "Active.mail");
  CHECK(mail.find("From: Alan.PA") != std::string::npos);
  CHECK(mail.find("Hello Adele, this is Alan.") != std::string::npos);
}

TEST_CASE("The web's network-mail room carries a message from Alan to Adele with Laurel 6 through the IFS 1.38.1 file server Ivy, whose mail server Laurel reaches as the one address of the registry PA in the Gateway's Pup-Network.directory: Laurel signs both in there, Alan fills in a New form, Subject Lunch, To Adele, and invokes Deliver, and Adele's New mail puts Alan's words in the Active.mail of her disk; written to build/InterimTests/network-mail-gateway.png, network-mail-ivy.png, network-mail-101.png and network-mail-102.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  const Room      room = WebRooms::room("network-mail.json");
  CabledRoomRun   roomRun(room);
  CabledStation&  gateway    = roomRun.station(0);
  CabledStation&  ivy        = roomRun.station(1);
  CabledStation&  alansAlto  = roomRun.station(2);
  CabledStation&  adelesAlto = roomRun.station(3);
  GatewayOperator gatewayOperator(&roomRun, &gateway);
  gatewayOperator.installTheOS();
  ivy.type(WebRooms::typedBy(room.machine(1), "Set the date"));
  alansAlto.type(WebRooms::typedBy(room.machine(2), "Sign in"));
  adelesAlto.type(WebRooms::typedBy(room.machine(3), "Sign in"));
  roomRun.runFor(ANSWER_CYCLES);
  ivy.type(WebRooms::typedBy(room.machine(1), "A date near 1984"));
  alansAlto.type(WebRooms::typedBy(room.machine(2), "User name"));
  adelesAlto.type(WebRooms::typedBy(room.machine(3), "User name"));
  roomRun.runFor(ANSWER_CYCLES);
  ivy.type(WebRooms::typedBy(room.machine(1), "Time zone"));
  alansAlto.type(WebRooms::typedBy(room.machine(2), "Password"));
  adelesAlto.type(WebRooms::typedBy(room.machine(3), "Password"));
  roomRun.runFor(EXECUTIVE_CYCLES);
  ivy.type(WebRooms::typedBy(room.machine(1), "Start IFS"));
  gatewayOperator.runTheGateway();
  alansAlto.type(WebRooms::typedBy(room.machine(2), "Start Laurel"));
  adelesAlto.type(WebRooms::typedBy(room.machine(3), "Start Laurel"));
  roomRun.runFor(LAUREL_CYCLES);
  sendAndReadALetter(&roomRun);
}

TEST_CASE("The network-mail room opened from its snapshot, with Ivy serving and Laurel open for Alan and Adele, needs only the letter: Alan delivers it and Adele reads it" * doctest::skip(!AltoIIPROMs::present() || !std::filesystem::exists(snapshotPath()) || !LongAcceptanceTests::requested()) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun roomRun(WebRooms::room("network-mail.json"), RoomSnapshot(snapshotPath()));
  sendAndReadALetter(&roomRun);
}

TEST_SUITE_END();

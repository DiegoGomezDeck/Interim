#include "doctest.h"

#include "acceptance/AltoIIDisks.hpp"
#include "acceptance/AltoIIPROMs.hpp"
#include "acceptance/CabledRoomRun.hpp"
#include "acceptance/CabledStation.hpp"
#include "acceptance/GatewayOperator.hpp"
#include "acceptance/LaurelUser.hpp"
#include "acceptance/LongAcceptanceTests.hpp"
#include "acceptance/PackFileWords.hpp"
#include "acceptance/WebRooms.hpp"

#include <string>
#include <vector>


TEST_SUITE_BEGIN("acceptance");

static const bool      WITHOUT_ROOM_PACKS = !AltoIIPROMs::present() || !AltoIIDisks::present("nonprog.dsk") || !AltoIIDisks::goodDiabloPresent("gateway.dsk44") || !AltoIIDisks::goodDiabloPresent("IFS.dsk") || !AltoIIDisks::tridentPresent("ivy.dsk300");
static const bool      LONG_SKIPPED       = WITHOUT_ROOM_PACKS || !LongAcceptanceTests::requested();
static const long long ANSWER_CYCLES      = 30000000;
static const long long EXECUTIVE_CYCLES   = 50000000;
static const long long LAUREL_CYCLES      = 540000000;
static const long long MAIL_CYCLES        = 120000000;
static const long long FORM_CYCLES        = 20000000;
static const int       NEW_FORM_X         = 90;
static const int       FIELD_X            = 125;
static const int       BODY_X             = 95;
static const int       DELIVER_X          = 515;
static const int       NEW_MAIL_X         = 255;
static const int       DISPLAY_X          = 88;
static const int       UPPER_MENU_Y       = 73;
static const int       MIDDLE_MENU_Y      = 253;
static const int       LOWER_MENU_Y       = 517;
static const int       SUBJECT_Y          = 540;
static const int       TO_Y               = 552;
static const int       CC_Y               = 564;
static const int       BODY_Y             = 588;

static std::string bytesOf(const std::vector<unsigned short>& words) {
  std::string bytes;
  for (const unsigned short word : words) {
    bytes += (char) (word >> 8);
    bytes += (char) (word & 0377);
  }
  return bytes;
}

TEST_CASE("The web's network-mail room carries a message from Alan to Adele with Laurel 6 through the IFS 1.38.1 file server Ivy, whose mail server Laurel reaches as the one address of the registry PA in the Gateway's Pup-Network.directory: Laurel signs both in there, Alan fills in a New form, Subject Lunch, To Adele, and invokes Deliver, and Adele's New mail puts Alan's words in the Active.mail of her disk; written to build/InterimTests/network-mail-gateway.png, network-mail-ivy.png, network-mail-101.png and network-mail-102.png" * doctest::skip(LONG_SKIPPED) * doctest::test_suite(LongAcceptanceTests::SUITE)) {
  CabledRoomRun   roomRun(WebRooms::room("network-mail.json"));
  CabledStation&  gateway    = roomRun.station(0);
  CabledStation&  ivy        = roomRun.station(1);
  CabledStation&  alansAlto  = roomRun.station(2);
  CabledStation&  adelesAlto = roomRun.station(3);
  LaurelUser      alan(&roomRun, &alansAlto);
  LaurelUser      adele(&roomRun, &adelesAlto);
  GatewayOperator gatewayOperator(&roomRun, &gateway);
  gatewayOperator.installTheOS();
  ivy.type("SetTime/mz\r");
  alansAlto.type("Login\r");
  adelesAlto.type("Login\r");
  roomRun.runFor(ANSWER_CYCLES);
  ivy.type("22-Dec-84 12:00\r");
  alansAlto.type("Alan\r");
  adelesAlto.type("Adele\r");
  roomRun.runFor(ANSWER_CYCLES);
  ivy.type("-1\r");
  alansAlto.type("alto\r");
  adelesAlto.type("alto\r");
  roomRun.runFor(EXECUTIVE_CYCLES);
  ivy.type("IFS\r");
  gatewayOperator.runTheGateway();
  alansAlto.type("Laurel\r");
  adelesAlto.type("Laurel\r");
  roomRun.runFor(LAUREL_CYCLES);
  alan.invoke(NEW_FORM_X, LOWER_MENU_Y);
  roomRun.runFor(FORM_CYCLES);
  alan.replace(FIELD_X, SUBJECT_Y, "Lunch");
  alan.replace(FIELD_X, TO_Y, "Adele");
  alan.remove(FIELD_X, CC_Y);
  alan.replace(BODY_X, BODY_Y, "Hello Adele, this is Alan.");
  alan.invoke(DELIVER_X, LOWER_MENU_Y);
  roomRun.runFor(MAIL_CYCLES);
  adele.invoke(NEW_MAIL_X, UPPER_MENU_Y);
  roomRun.runFor(MAIL_CYCLES);
  adele.invoke(DISPLAY_X, MIDDLE_MENU_Y);
  roomRun.runFor(MAIL_CYCLES);
  const std::string gatewayScreen = gateway.writeScreen("network-mail-gateway.png");
  const std::string ivyScreen     = ivy.writeScreen("network-mail-ivy.png");
  const std::string alanScreen    = alansAlto.writeScreen("network-mail-101.png");
  const std::string adeleScreen   = adelesAlto.writeScreen("network-mail-102.png");
  INFO(gatewayScreen);
  INFO(ivyScreen);
  INFO(alanScreen);
  INFO(adeleScreen);
  const std::string mail = bytesOf(PackFileWords::of(adelesAlto.pack(), "Active.mail"));
  CHECK(mail.find("From: Alan.PA") != std::string::npos);
  CHECK(mail.find("Hello Adele, this is Alan.") != std::string::npos);
}

TEST_SUITE_END();

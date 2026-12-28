#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "log/LogText.hpp"
#include "session/Speed.hpp"


static const char* const TWO_ALTOS = R"json({"name":"Bravo prints on the Dover","machines":[{"label":"101: Bravo","drive0":null},{"label":"102: Spruce","drive0":null}]})json";
static const char* const ONE_ALTO  = R"json({"name":"Alone","machines":[{"label":"Alone","drive0":null}]})json";

TEST_CASE("LogText names the version as its file writes it, with no end of line") {
  CHECK(LogText::version("Version 1.0 (2026-12-28, 0d9f6043)\n") == "Interim: version 1.0 (2026-12-28, 0d9f6043)");
}

TEST_CASE("LogText tells the room that starts, its Altos and from where") {
  const Room room = RoomJSON::read("rooms/two.json", TWO_ALTOS);
  CHECK(LogText::startsFromScratch(room) == "Interim: room \"Bravo prints on the Dover\" starts, 2 Altos, from scratch");
  CHECK(LogText::startsFromSnapshot(room, "Ready to print") == "Interim: room \"Bravo prints on the Dover\" starts, 2 Altos, from the snapshot \"Ready to print\"");
  CHECK(LogText::startsFromScratch(RoomJSON::read("rooms/one.json", ONE_ALTO)) == "Interim: room \"Alone\" starts, 1 Alto, from scratch");
}

TEST_CASE("LogText tells why a room did not start") {
  CHECK(LogText::notStarted("no Trident pack image file spruce.dsk300") == "Interim: room not started: no Trident pack image file spruce.dsk300");
}

TEST_CASE("LogText tells how long an Alto took to be ready, in whole milliseconds") {
  CHECK(LogText::ready("102: Spruce", 2310.2) == "Interim: 102: Spruce is ready in 2310 ms");
}

TEST_CASE("LogText tells how slow a room is, and for how many seconds it was") {
  CHECK(LogText::slow(Speed(4586400, 1000, 60, 600)) == "Interim: room is slow: 0.78× real time");
  CHECK(LogText::backToRealTime(41800) == "Interim: room is back to real time after 42 s");
}

TEST_CASE("LogText tells where an Alto halted and why") {
  CHECK(LogText::halted("101: Bravo", "the microcode jumped to 0", 1234567) == "Interim: 101: Bravo halted at cycle 1234567: the microcode jumped to 0");
}

TEST_CASE("LogText tells how long the host waited for the Altos") {
  CHECK(LogText::hostWaited(5230.4) == "Interim: the screen and the input waited for the Altos 5230 ms");
}

TEST_CASE("LogText tells the snapshot saved, the one not saved and the one refused") {
  CHECK(LogText::snapshotSaved("before printing") == "Interim: snapshot \"before printing\" saved");
  CHECK(LogText::snapshotNotSaved("101: Bravo has halted") == "Interim: snapshot not saved: 101: Bravo has halted");
  CHECK(LogText::snapshotRefused("old one", "the snapshot is damaged") == "Interim: snapshot \"old one\" refused: the snapshot is damaged");
}

TEST_CASE("LogText tells the peers of the cable") {
  CHECK(LogText::peerJoined("192.168.1.20") == "Interim: peer 192.168.1.20 joined the cable");
  CHECK(LogText::peerLeft("192.168.1.20") == "Interim: peer 192.168.1.20 left the cable");
  CHECK(LogText::couldNotSendTo("Interim on iPad") == "Interim: could not send a packet to Interim on iPad");
}

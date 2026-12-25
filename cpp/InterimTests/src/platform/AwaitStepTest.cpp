#include "doctest.h"

#include "fakes/OperatedRoomSpy.hpp"
#include "running/AwaitStep.hpp"
#include "timing/AltoTiming.hpp"

#include <stdexcept>


static const long long SECOND = AltoTiming::CYCLES_PER_SECOND;

TEST_CASE("AwaitStep runs its room until the screen of its station shows the text, which it looks for each second of Alto time") {
  OperatedRoomSpy room;
  room.showAfter(2 * SECOND + 1, "Alto Executive/");
  AwaitStep(0, 100 * SECOND, "Alto Executive/").performOn(&room);
  CHECK(room.ran() == 3 * SECOND);
}

TEST_CASE("AwaitStep fails, saying what it waited for, when the text does not show in the cycles it is given, and runs no more than those") {
  OperatedRoomSpy room;
  CHECK_THROWS_WITH_AS(AwaitStep(1, SECOND + 5, "Mailbox empty").performOn(&room), "after 5880005 cycles Alto 1 does not show \"Mailbox empty\"", std::runtime_error);
  CHECK(room.ran() == SECOND + 5);
}

TEST_CASE("AwaitStep fails at once when its station falls into Swat, the debugger, as the text will not show") {
  OperatedRoomSpy room;
  room.fallIntoSwat();
  CHECK_THROWS_WITH_AS(AwaitStep(0, 100 * SECOND, "Alto Executive/").performOn(&room), "Alto 0 is in Swat and does not show \"Alto Executive/\"", std::runtime_error);
  CHECK(room.ran() == 0);
}

TEST_CASE("AwaitStep may wait for a text of Swat itself") {
  OperatedRoomSpy room;
  room.fallIntoSwat();
  room.showAfter(0, "CallSubSys error");
  CHECK_NOTHROW(AwaitStep(0, SECOND, "CallSubSys error").performOn(&room));
}

TEST_CASE("AwaitStep may last all the cycles it is given") {
  CHECK(AwaitStep(0, 700, "Done").cycles() == 700);
}

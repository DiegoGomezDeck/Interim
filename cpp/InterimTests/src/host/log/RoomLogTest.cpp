#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"
#include "fakes/LogSinkSpy.hpp"
#include "fakes/MillisClockFake.hpp"
#include "log/RoomLog.hpp"
#include "session/Speed.hpp"

#include <string>
#include <vector>


static const Speed IN_REAL_TIME(5880000, 1000, 60, 600);
static const Speed LATE(4586400, 1000, 60, 600);

class RoomLogRig {
private:
  MillisClockFake _clock;
  LogSinkSpy      _sink;
  RoomLog         _log;

public:
  RoomLogRig() :
    _clock(),
    _sink(),
    _log(RoomJSON::read("rooms/two.json", R"json({"name":"Two","machines":[{"label":"101: Bravo","drive0":null},{"label":"102: Spruce","drive0":null}]})json"), &_clock, &_sink)
  {
  }

  RoomLog* log() {
    return &_log;
  }

  const std::vector<std::string>& lines() const {
    return _sink.lines();
  }

  void run(int machine, const Speed& speed, int fromSecond, int toSecond) {
    for (int second = fromSecond; second <= toSecond; second++) {
      _clock.setNowMillis(second * 1000);
      _log.ran(machine, speed);
    }
  }

};

TEST_CASE("RoomLog writes a line when an Alto is ready, by its label") {
  RoomLogRig room;
  room.log()->ready(1, 2310);
  CHECK(room.lines() == std::vector<std::string>{ "Interim: 102: Spruce is ready in 2310 ms" });
}

TEST_CASE("RoomLog writes one line when the room turns slow and one when it is back to real time, not one a second") {
  RoomLogRig room;
  room.run(0, LATE, 1, 42);
  room.run(0, IN_REAL_TIME, 43, 100);
  CHECK(room.lines() == std::vector<std::string>{ "Interim: room is slow: 0.78× real time", "Interim: room is back to real time after 42 s" });
}

TEST_CASE("RoomLog writes where an Alto halted, and does not take it for a slow one") {
  RoomLogRig room;
  room.log()->halted(0, "the microcode jumped to 0", 1234567);
  room.run(0, Speed(0, 1000, 60, 600), 1, 60);
  CHECK(room.lines() == std::vector<std::string>{ "Interim: 101: Bravo halted at cycle 1234567: the microcode jumped to 0" });
}

TEST_CASE("RoomLog measures again an Alto that halted once it is powered on") {
  RoomLogRig room;
  room.log()->halted(0, "the microcode jumped to 0", 1234567);
  room.log()->powered(0, false);
  room.log()->powered(0, true);
  room.run(0, LATE, 1, 11);
  CHECK(room.lines().back() == "Interim: room is slow: 0.78× real time");
}

TEST_CASE("RoomLog writes how long the host waited for the room") {
  RoomLogRig room;
  room.log()->hostWaited(5230);
  CHECK(room.lines() == std::vector<std::string>{ "Interim: the screen and the input waited for the Altos 5230 ms" });
}

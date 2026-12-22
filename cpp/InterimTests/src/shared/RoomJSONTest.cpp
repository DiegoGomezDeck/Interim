#include "doctest.h"

#include "RoomJSON.hpp"
#include "RoomPlan.hpp"

#include <stdexcept>
#include <string>


static const std::string MUSIC_AND_SMALLTALK = "{\"name\": \"Alto I Music and Alto II Smalltalk-76\", \"description\": \"Two Altos side by side\", "
                                               "\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}, {\"run\": \"xmsmall\", \"label\": \"Alto II XM\"}]}";

TEST_CASE("RoomJSON reads the name and description of a room, as a run file names them") {
  const RoomPlan room = RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK);
  CHECK(room.name() == "Alto I Music and Alto II Smalltalk-76");
  CHECK(room.description() == "Two Altos side by side");
}

TEST_CASE("RoomJSON reads the machines of a room in their order, each the run of its Alto and the label it shows") {
  const RoomPlan room = RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK);
  REQUIRE(room.size() == 2);
  CHECK(room.machine(0).run() == "music");
  CHECK(room.machine(0).label() == "Alto I");
  CHECK(room.machine(1).run() == "xmsmall");
  CHECK(room.machine(1).label() == "Alto II XM");
}

TEST_CASE("RoomJSON names a room that says no name by its file name without .json, and gives it no description, as RunJSON does a run") {
  const RoomPlan room = RoomJSON::read("music-xmsmall.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}]}");
  CHECK(room.name() == "music-xmsmall");
  CHECK(room.description().empty());
}

TEST_CASE("RoomJSON reads the background of a room, as RunJSON does a run's") {
  const RoomPlan room = RoomJSON::read("x.json", "{\"backgroundColor\": \"#24483e\", \"backgroundImage\": \"backgrounds/parc.jpg\", \"backgroundFit\": \"fit\", \"backgroundCredit\": \"PARC, 2006\", "
                                                 "\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}]}");
  CHECK(room.background().color() == "#24483e");
  CHECK(room.background().image() == "backgrounds/parc.jpg");
  CHECK(room.background().fit() == "fit");
  CHECK(room.background().credit() == "PARC, 2006");
}

TEST_CASE("RoomJSON gives a room that says no background none") {
  const RoomPlan room = RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK);
  CHECK_FALSE(room.background().hasColor());
  CHECK_FALSE(room.background().hasImage());
}

TEST_CASE("RoomJSON refuses a backgroundColor that is not a color, naming the room") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"backgroundColor\": \"green\", \"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}]}"),
                       "the room x.json says backgroundColor \"green\": it is a color written \"#rrggbb\", in hexadecimal", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a room that is not JSON, as RunJSON refuses a run") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": "),
                       "the room x.json is not JSON (expected a string, true, false, null or a list at character 14)", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a room with no machine") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"name\": \"Empty\"}"),
                       "the room x.json has no machines: it is a list of machines, each with a run and a label", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": []}"),
                       "the room x.json has no machines: it is a list of machines, each with a run and a label", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses machines that are not a list") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": \"music\"}"),
                       "the room x.json says machines \"music\": it is a list of machines, each with a run and a label", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": null}"),
                       "the room x.json says machines null: it is a list of machines, each with a run and a label", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a machine without a run or a label, both strings and not empty, counting the machines from 1 as RunJSON counts the commands") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}, {\"label\": \"Alto II XM\"}]}"),
                       "the room x.json has machine 2 without a run or a label: a machine has both, as strings", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"music\"}]}"),
                       "the room x.json has machine 1 without a run or a label: a machine has both, as strings", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"\", \"label\": \"Alto I\"}]}"),
                       "the room x.json has machine 1 without a run or a label: a machine has both, as strings", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": true, \"label\": \"Alto I\"}]}"),
                       "the room x.json has machine 1 without a run or a label: a machine has both, as strings", std::invalid_argument);
}

TEST_CASE("RoomJSON reads the Ethernet host address of a machine in octal, as RunJSON reads a run's, for the machine to take instead of its run's") {
  const RoomPlan room = RoomJSON::read("ftp.json", "{\"machines\": [{\"run\": \"ftp-server\", \"label\": \"File server\", \"hostAddress\": \"2\"}, "
                                                   "{\"run\": \"xmsmall\", \"label\": \"Your Alto\", \"hostAddress\": \"375\"}]}");
  CHECK(room.machine(0).hasHostAddress());
  CHECK(room.machine(0).hostAddress() == 02);
  CHECK(room.machine(1).hostAddress() == 0375);
}

TEST_CASE("RoomJSON reads a machine that says no hostAddress as one on the host address of its run") {
  CHECK_FALSE(RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK).machine(0).hasHostAddress());
}

TEST_CASE("RoomJSON refuses a machine's hostAddress in HostAddress's words, as RunJSON refuses a run's") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\"}, {\"run\": \"xmsmall\", \"label\": \"Alto II XM\", \"hostAddress\": \"0\"}]}"),
                       "the room x.json says machine 2's hostAddress \"0\": it is the Alto's Ethernet host address in octal, \"1\" to \"375\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"music\", \"label\": \"Alto I\", \"hostAddress\": null}]}"),
                       "the room x.json says machine 1's hostAddress null: it is the Alto's Ethernet host address in octal, \"1\" to \"375\"", std::invalid_argument);
}

TEST_CASE("RoomJSON keeps the file of a room, which its complaints name") {
  CHECK(RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK).file() == "music-xmsmall.json");
}

TEST_CASE("RoomJSON reads the help of a room, and gives a room that says none no help, as RunJSON does a run") {
  CHECK(RoomJSON::read("two.json", "{\"help\": \"Type `Ftp` on both\", \"machines\": [{\"run\": \"diag\", \"label\": \"101\"}]}").help() == "Type `Ftp` on both");
  CHECK(RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK).help().empty());
}

TEST_CASE("RoomJSON reads the screenshot of a room, a path in the restricted resources as a run's, and gives a room that says none no screenshot of its own") {
  CHECK(RoomJSON::read("maze.json", "{\"screenshot\": \"screenshots/network-maze-war.png\", \"machines\": [{\"run\": \"games\", \"label\": \"101\"}]}").screenshot() == "screenshots/network-maze-war.png");
  CHECK(RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK).screenshot().empty());
}

TEST_CASE("RoomJSON reads the help and the commands a machine gives, the commands as RunJSON reads a run's, in their order") {
  const RoomPlan room = RoomJSON::read("two.json", "{\"machines\": [{\"run\": \"diag\", \"label\": \"101\", \"help\": \"Retrieve it\", "
                                                   "\"commands\": [{\"label\": \"Start FTP\", \"text\": \"Ftp\"}, {\"label\": \"Station 102\", \"text\": \"102#\"}]}]}");
  REQUIRE(room.machine(0).givesHelp());
  CHECK(room.machine(0).help() == "Retrieve it");
  REQUIRE(room.machine(0).givesCommands());
  REQUIRE(room.machine(0).commands().size() == 2);
  CHECK(room.machine(0).commands()[0].label() == "Start FTP");
  CHECK(room.machine(0).commands()[0].text() == "Ftp");
  CHECK(room.machine(0).commands()[1].label() == "Station 102");
  CHECK(room.machine(0).commands()[1].typed() == "102#\r");
}

TEST_CASE("RoomJSON reads a machine that says no help and no commands as one that gives neither, and one that says an empty list of commands as one that gives none") {
  const RoomPlan room = RoomJSON::read("two.json", "{\"machines\": [{\"run\": \"diag\", \"label\": \"101\"}, {\"run\": \"diag\", \"label\": \"102\", \"commands\": []}]}");
  CHECK_FALSE(room.machine(0).givesHelp());
  CHECK_FALSE(room.machine(0).givesCommands());
  CHECK(room.machine(1).givesCommands());
  CHECK(room.machine(1).commands().empty());
}

TEST_CASE("RoomJSON refuses a machine's commands in the words of RunJSON, naming the machine, counting from 1") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"diag\", \"label\": \"101\"}, {\"run\": \"diag\", \"label\": \"102\", \"commands\": \"Ftp\"}]}"),
                       "the room x.json says machine 2's commands \"Ftp\": it is a list of commands, each with a label and a text", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"diag\", \"label\": \"101\", \"commands\": [{\"label\": \"Start FTP\", \"text\": \"Ftp\"}, {\"label\": \"Station 102\"}]}]}"),
                       "the room x.json has machine 1's command 2 without a label or a text: a command has both, as strings", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a machine's help that is not a string") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"run\": \"diag\", \"label\": \"101\", \"help\": null}]}"),
                       "the room x.json says machine 1's help null: it is a text, as a run's help", std::invalid_argument);
}

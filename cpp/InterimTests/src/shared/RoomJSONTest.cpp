#include "doctest.h"

#include "Room.hpp"
#include "RoomJSON.hpp"

#include <stdexcept>
#include <string>
#include <vector>


static const std::string MUSIC_AND_SMALLTALK = "{\"name\": \"Alto I Music and Alto II Smalltalk-76\", \"description\": \"Two Altos side by side\", "
                                               "\"machines\": [{\"label\": \"Alto I\", \"name\": \"Smalltalk-72 Music System\", \"system\": \"Alto I\", \"drive0\": \"contralto2/Disks/music.dsk\"}, "
                                               "{\"label\": \"Alto II XM\", \"drive0\": \"contralto2/Disks/xmsmall.dsk\"}]}";

TEST_CASE("RoomJSON reads the topics of a room, said once for all its Altos, and those of a run it opens as a room of one Alto") {
  CHECK(RoomJSON::read("x.json", "{\"topics\": [\"games\", \"network\"], \"machines\": [{\"label\": \"One\", \"drive0\": null}]}").topics() == std::vector<std::string>{"games", "network"});
  CHECK(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}").topics().empty());
  CHECK(RoomJSON::read("x.json", "{\"topics\": [\"demos\"], \"drive0\": null, \"snapshots\": []}").topics() == std::vector<std::string>{"demos"});
}

TEST_CASE("RoomJSON reads whether a room is featured, as RunJSON does of a run: it is not unless it says so") {
  CHECK(RoomJSON::read("x.json", "{\"featured\": true, \"machines\": [{\"label\": \"One\", \"drive0\": null}]}").featured());
  CHECK_FALSE(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}").featured());
  CHECK(RoomJSON::read("x.json", "{\"featured\": true, \"drive0\": null, \"snapshots\": []}").featured());
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"featured\": \"yes\", \"machines\": [{\"label\": \"One\", \"drive0\": null}]}"),
                       "the room x.json says featured \"yes\": it is true or false", std::invalid_argument);
}

TEST_CASE("RoomJSON reads the label of a room or of a run whose program was written for another machine and changed to run on the Alto: Backport, or Partial backport when only a part of it was") {
  CHECK(RoomJSON::read("x.json", "{\"backport\": \"full\", \"drive0\": null}").cardLabel() == "Backport");
  CHECK(RoomJSON::read("x.json", "{\"backport\": \"partial\", \"drive0\": null, \"snapshots\": []}").cardLabel() == "Partial backport");
  CHECK(RoomJSON::read("x.json", "{\"backport\": \"partial\", \"machines\": [{\"label\": \"One\", \"drive0\": null}]}").cardLabel() == "Partial backport");
}

TEST_CASE("RoomJSON gives no backport label to a room or a run that does not say one, as most programs were written for the Alto") {
  CHECK(RoomJSON::read("x.json", "{\"drive0\": null}").cardLabel().empty());
  CHECK(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}").cardLabel().empty());
}

TEST_CASE("RoomJSON reads the entry of the Encyclopedia that tells the story of a room or of a run, and none when it does not say one") {
  CHECK(RoomJSON::read("x.json", "{\"entry\": \"pygmalion\", \"drive0\": null, \"backport\": \"full\", \"snapshots\": []}").entry() == "pygmalion");
  CHECK(RoomJSON::read("x.json", "{\"entry\": \"laurel\", \"machines\": [{\"label\": \"One\", \"drive0\": null}]}").entry() == "laurel");
  CHECK(RoomJSON::read("x.json", "{\"drive0\": null}").entry().empty());
  CHECK(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}]}").entry().empty());
}

TEST_CASE("RoomJSON refuses a backport other than full or partial, naming the room or the run") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"backport\": true, \"machines\": [{\"label\": \"One\", \"drive0\": null}]}"),
                       "the room x.json says backport true: it is \"full\" or \"partial\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"backport\": \"half\", \"drive0\": null}"),
                       "the run x.json says backport \"half\": it is \"full\" or \"partial\"", std::invalid_argument);
}

TEST_CASE("RoomJSON reads the label of a room or of a run whose program was written in our time: Modern, and the year it was written") {
  CHECK(RoomJSON::read("x.json", "{\"modern\": \"2026\", \"drive0\": null}").cardLabel() == "Modern, 2026");
  CHECK(RoomJSON::read("x.json", "{\"modern\": \"2027\", \"machines\": [{\"label\": \"One\", \"drive0\": null}]}").cardLabel() == "Modern, 2027");
}

TEST_CASE("RoomJSON refuses a modern that is not a year of four digits, naming the room or the run") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"modern\": true, \"machines\": [{\"label\": \"One\", \"drive0\": null}]}"),
                       "the room x.json says modern true: it is the year its program was written, as \"2026\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"modern\": \"202\", \"drive0\": null}"),
                       "the run x.json says modern \"202\": it is the year its program was written, as \"2026\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"modern\": \"20x6\", \"drive0\": null}"),
                       "the run x.json says modern \"20x6\": it is the year its program was written, as \"2026\"", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a room or a run that says both a backport and modern, as its card has one label") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"modern\": \"2026\", \"backport\": \"full\", \"drive0\": null}"),
                       "the run x.json says both backport and modern: a program is one or the other", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses the topics that RunJSON refuses, naming the room") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"topics\": \"games\", \"machines\": [{\"label\": \"One\", \"drive0\": null}]}"),
                       "the room x.json says topics \"games\": it is a list of topics", std::invalid_argument);
}

TEST_CASE("RoomJSON reads the name and description of a room, as a run file names them") {
  const Room room = RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK);
  CHECK(room.name() == "Alto I Music and Alto II Smalltalk-76");
  CHECK(room.description() == "Two Altos side by side");
}

TEST_CASE("RoomJSON reads the machines of a room in their order, each the label it shows and the run of its Alto, said as a run file says it") {
  const Room room = RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK);
  REQUIRE(room.size() == 2);
  CHECK(room.machine(0).label() == "Alto I");
  CHECK(room.machine(0).run().name() == "Smalltalk-72 Music System");
  CHECK(room.machine(0).run().systemName() == "Alto I");
  CHECK(room.machine(0).run().drive0() == "contralto2/Disks/music.dsk");
  CHECK(room.machine(1).label() == "Alto II XM");
  CHECK(room.machine(1).run().systemName() == "Alto II XM");
  CHECK(room.machine(1).run().drive0() == "contralto2/Disks/xmsmall.dsk");
}

TEST_CASE("RoomJSON gives the run of each machine a file of its own, the room's and the machine's place in it from 1, which a host names its files after") {
  const Room room = RoomJSON::read("music-xmsmall.json", MUSIC_AND_SMALLTALK);
  CHECK(room.machine(0).run().file() == "music-xmsmall-1.json");
  CHECK(room.machine(1).run().file() == "music-xmsmall-2.json");
}

TEST_CASE("RoomJSON reads the help and the commands of a machine as a run's") {
  const Room room = RoomJSON::read("two.json", "{\"machines\": [{\"label\": \"101\", \"drive0\": null, \"help\": \"Retrieve it\", "
                                               "\"commands\": [{\"label\": \"Start FTP\", \"text\": \"Ftp\"}, {\"label\": \"Station 102\", \"text\": \"102#\"}]}]}");
  CHECK(room.machine(0).run().help() == "Retrieve it");
  REQUIRE(room.machine(0).run().commands().size() == 2);
  CHECK(room.machine(0).run().commands()[0].label() == "Start FTP");
  CHECK(room.machine(0).run().commands()[1].typed() == "102#\r");
}

TEST_CASE("RoomJSON reads the keys that each machine of a room boots with held down, as a run's") {
  const Room room = RoomJSON::read("two.json", "{\"machines\": [{\"label\": \"Server\", \"drive0\": null}, {\"label\": \"New\", \"bootKeys\": [\"BS\", \"QUOTE\"], \"drive0\": null}]}");
  CHECK(room.machine(0).run().bootKeys().empty());
  CHECK(room.machine(1).run().bootKeys() == std::vector<std::string>({ "BS", "QUOTE" }));
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"bootKeys\": true, \"drive0\": null}]}"),
                       "machine 1 of the room x.json says bootKeys true: it is a list of keys", std::invalid_argument);
}

TEST_CASE("RoomJSON reads how each machine of a room is powered, as a run's") {
  const Room room = RoomJSON::read("two.json", "{\"machines\": [{\"label\": \"Server\", \"drive0\": null}, {\"label\": \"User\", \"power\": \"button\", \"drive0\": null}]}");
  CHECK(room.machine(0).run().startsByItself());
  CHECK_FALSE(room.machine(1).run().startsByItself());
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"power\": \"off\", \"drive0\": null}]}"),
                       "machine 1 of the room x.json says power \"off\": it is \"auto+button\", \"auto\" or \"button\"", std::invalid_argument);
}

TEST_CASE("RoomJSON names a room that says no name by its file name without .json, and gives it no description and no help, as RunJSON does a run") {
  const Room room = RoomJSON::read("music-xmsmall.json", "{\"machines\": [{\"label\": \"Alto I\", \"drive0\": null}]}");
  CHECK(room.name() == "music-xmsmall");
  CHECK(room.description().empty());
  CHECK(room.help().empty());
}

TEST_CASE("RoomJSON reads the help of a room") {
  CHECK(RoomJSON::read("two.json", "{\"help\": \"Type `Ftp` on both\", \"machines\": [{\"label\": \"101\", \"drive0\": null}]}").help() == "Type `Ftp` on both");
}

TEST_CASE("RoomJSON reads the screenshot of a room, a path in the restricted resources as a run's") {
  CHECK(RoomJSON::read("maze.json", "{\"screenshot\": \"screenshots/network-maze-war.png\", \"machines\": [{\"label\": \"101\", \"drive0\": null}]}").screenshot() == "screenshots/network-maze-war.png");
}

TEST_CASE("RoomJSON gives every machine the background of the room, read as RunJSON reads a run's, over the one the machine says") {
  const Room room = RoomJSON::read("x.json", "{\"backgroundColor\": \"#f3ead2\", \"backgroundImage\": \"backgrounds/parc.jpg\", \"backgroundFit\": \"fit\", \"backgroundCredit\": \"PARC, 2006\", "
                                             "\"machines\": [{\"label\": \"One\", \"drive0\": null}, {\"label\": \"Two\", \"drive0\": null, \"backgroundColor\": \"#24483e\"}]}");
  CHECK(room.background().color() == "#f3ead2");
  CHECK(room.background().image() == "backgrounds/parc.jpg");
  CHECK(room.background().fit() == "fit");
  CHECK(room.background().credit() == "PARC, 2006");
  CHECK(room.machine(1).run().background().color() == "#f3ead2");
}

TEST_CASE("RoomJSON gives a room that says no background none, whatever its machines say") {
  const Room room = RoomJSON::read("plain.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null, \"backgroundColor\": \"#24483e\"}]}");
  CHECK_FALSE(room.background().hasColor());
  CHECK_FALSE(room.background().hasImage());
}

TEST_CASE("RoomJSON refuses a backgroundColor that is not a color, naming the room") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"backgroundColor\": \"green\", \"machines\": [{\"label\": \"Alto I\", \"drive0\": null}]}"),
                       "the room x.json says backgroundColor \"green\": it is a color written \"#rrggbb\", in hexadecimal", std::invalid_argument);
}

TEST_CASE("RoomJSON reads a run file, which says a drive0 and no machines, as a room of one Alto on that run") {
  const Room room = RoomJSON::read("music.json", "{\"name\": \"Smalltalk-72 Music System\", \"description\": \"Plays\", \"help\": \"Type `music`\", \"screenshot\": \"screenshots/music.png\", "
                                                 "\"system\": \"Alto I\", \"backgroundColor\": \"#f3ead2\", \"drive0\": \"contralto2/Disks/music.dsk\"}");
  CHECK(room.name() == "Smalltalk-72 Music System");
  CHECK(room.description() == "Plays");
  CHECK(room.help().empty());
  CHECK(room.screenshot() == "screenshots/music.png");
  CHECK(room.background().color() == "#f3ead2");
  REQUIRE(room.size() == 1);
  CHECK(room.machine(0).label() == "Smalltalk-72 Music System");
  CHECK_FALSE(room.machine(0).isOnTheRoomCable());
  CHECK(room.machine(0).run().file() == "music.json");
  CHECK(room.machine(0).run().help() == "Type `music`");
  CHECK(room.machine(0).run().systemName() == "Alto I");
  CHECK(room.machine(0).run().drive0() == "contralto2/Disks/music.dsk");
}

TEST_CASE("RoomJSON refuses what RunJSON refuses in a run file, in its words") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"drive0\": null, \"controlRAM\": \"2K\"}"),
                       "the run x.json says controlRAM \"2K\": it is \"1K\" or \"3K\"", std::invalid_argument);
}

TEST_CASE("RoomJSON names a machine by its place in the room, and the one of a run file as RunJSON names the run") {
  const Room room = RoomJSON::read("two.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}, {\"label\": \"Two\", \"drive0\": null}]}");
  CHECK(RoomJSON::nameOfMachine("two.json", room, 1) == "machine 2 of the room two.json");
  CHECK(RoomJSON::nameOfMachine("x.json", RoomJSON::read("x.json", "{\"drive0\": null}"), 0) == "the run x.json");
}

TEST_CASE("RoomJSON refuses a room that is not JSON, as RunJSON refuses a run") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": "),
                       "the room x.json is not JSON (expected a string, true, false, null, an object or a list at character 14)", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a room with no machine") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"name\": \"Empty\"}"),
                       "the room x.json has no machines: it is a list of machines, each a label and a run", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": []}"),
                       "the room x.json has no machines: it is a list of machines, each a label and a run", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses machines that are not a list") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": \"music\"}"),
                       "the room x.json says machines \"music\": it is a list of machines, each a label and a run", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": null}"),
                       "the room x.json says machines null: it is a list of machines, each a label and a run", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a machine without a label, a string and not empty, counting the machines from 1 as RunJSON counts the commands") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"Alto I\", \"drive0\": null}, {\"drive0\": null}]}"),
                       "machine 2 of the room x.json has no label: it is the text the machine shows", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"\", \"drive0\": null}]}"),
                       "machine 1 of the room x.json has no label: it is the text the machine shows", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": true, \"drive0\": null}]}"),
                       "machine 1 of the room x.json has no label: it is the text the machine shows", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses what RunJSON refuses in a run, in its words, naming the machine and the room") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"Alto I\", \"run\": \"music\"}]}"),
                       "machine 1 of the room x.json has no drive0: it names the pack of drive 0, or null", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"Alto I\", \"drive0\": null, \"controlRAM\": \"2K\"}]}"),
                       "machine 1 of the room x.json says controlRAM \"2K\": it is \"1K\" or \"3K\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"Alto I\", \"drive0\": null, \"hostAddress\": \"0\"}]}"),
                       "machine 1 of the room x.json says hostAddress \"0\": it is the Alto's Ethernet host address in octal, \"1\" to \"375\"", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"101\", \"drive0\": null, \"commands\": [{\"label\": \"Station 102\"}]}]}"),
                       "machine 1 of the room x.json has command 1 without a label or a text: a command has both, as strings", std::invalid_argument);
}

TEST_CASE("RoomJSON puts a machine that says a hostAddress on the room's cable, and one that says none off it, on the host address of a run that says none") {
  const Room room = RoomJSON::read("two.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null, \"hostAddress\": \"2\"}, {\"label\": \"Two\", \"drive0\": null}]}");
  CHECK(room.machine(0).isOnTheRoomCable());
  CHECK(room.machine(0).run().hostAddress() == 02);
  CHECK_FALSE(room.machine(1).isOnTheRoomCable());
  CHECK(room.machine(1).run().hostAddress() == 042);
}

TEST_CASE("RoomJSON refuses two machines at one hostAddress, as each Alto on a cable has a host address of its own") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null, \"hostAddress\": \"2\"}, {\"label\": \"Alone\", \"drive0\": null}, "
                                                "{\"label\": \"Two\", \"drive0\": null, \"hostAddress\": \"02\"}]}"),
                       "machine 3 of the room x.json says hostAddress \"2\", which machine 1 has: each Alto on the room's cable has a host address of its own", std::invalid_argument);
}

TEST_CASE("RoomJSON lets a machine off the room's cable be on the host address of one on it, as only the cable needs them apart") {
  const Room room = RoomJSON::read("two.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null, \"hostAddress\": \"42\"}, {\"label\": \"Two\", \"drive0\": null}]}");
  CHECK(room.machine(0).run().hostAddress() == room.machine(1).run().hostAddress());
}

TEST_CASE("RoomJSON reads the snapshots a room names in their order, each a label, a file in the restricted resources and a help, none by default") {
  const Room room = RoomJSON::read("x.json", "{\"snapshots\": [{\"label\": \"Gateway ready\", \"file\": \"snapshots/ready.snapshot\", \"help\": \"Type `SetTime`\"}, "
                                             "{\"label\": \"Time set\", \"file\": \"snapshots/set.snapshot\"}], \"machines\": [{\"label\": \"101\", \"drive0\": null}]}");
  REQUIRE(room.snapshots().size() == 2);
  CHECK(room.snapshots()[0].label() == "Gateway ready");
  CHECK(room.snapshots()[0].file() == "snapshots/ready.snapshot");
  CHECK(room.snapshots()[0].help() == "Type `SetTime`");
  CHECK(room.snapshots()[1].label() == "Time set");
  CHECK(room.snapshots()[1].file() == "snapshots/set.snapshot");
  CHECK(room.snapshots()[1].help().empty());
}

TEST_CASE("RoomJSON reads the short name of a snapshot, its label by default") {
  const Room room = RoomJSON::read("x.json", "{\"snapshots\": [{\"label\": \"The Gateway is ready: only SetTime is left\", \"name\": \"Gateway ready\", \"file\": \"snapshots/ready.snapshot\"}, "
                                             "{\"label\": \"Time set\", \"file\": \"snapshots/set.snapshot\"}], \"machines\": [{\"label\": \"101\", \"drive0\": null}]}");
  REQUIRE(room.snapshots().size() == 2);
  CHECK(room.snapshots()[0].name() == "Gateway ready");
  CHECK(room.snapshots()[1].name() == "Time set");
}

TEST_CASE("RoomJSON gives a room that names no snapshots none") {
  CHECK(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"101\", \"drive0\": null}]}").snapshots().empty());
}

TEST_CASE("RoomJSON refuses snapshots that are not a list, as RunJSON refuses the commands of a run") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"snapshots\": \"snapshots/ready.snapshot\", \"machines\": [{\"label\": \"101\", \"drive0\": null}]}"),
                       "the room x.json says snapshots \"snapshots/ready.snapshot\": it is a list of snapshots, each with a label and a file", std::invalid_argument);
}

TEST_CASE("RoomJSON refuses a snapshot without a label or a file, naming the room and the snapshot's place in the list, counted from 1 as RunJSON counts the commands") {
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"snapshots\": [{\"label\": \"Ready\", \"file\": \"snapshots/ready.snapshot\"}, {\"label\": \"Time set\"}], \"machines\": [{\"label\": \"101\", \"drive0\": null}]}"),
                       "the room x.json has snapshot 2 without a label or a file: a snapshot has both, as strings", std::invalid_argument);
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"snapshots\": [{\"label\": \"\", \"file\": \"snapshots/ready.snapshot\"}], \"machines\": [{\"label\": \"101\", \"drive0\": null}]}"),
                       "the room x.json has snapshot 1 without a label or a file: a snapshot has both, as strings", std::invalid_argument);
}

TEST_CASE("RoomJSON reads the snapshots a run file names as a room's, and refuses them in the same words, naming the run") {
  const Room room = RoomJSON::read("games.json", "{\"name\": \"Games\", \"drive0\": null, \"snapshots\": [{\"label\": \"Trek started\", \"file\": \"snapshots/trek.snapshot\"}]}");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].label() == "Trek started");
  CHECK(room.snapshots()[0].file() == "snapshots/trek.snapshot");
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"drive0\": null, \"snapshots\": [{\"label\": \"Ready\"}]}"),
                       "the run x.json has snapshot 1 without a label or a file: a snapshot has both, as strings", std::invalid_argument);
}

TEST_CASE("RoomJSON reads a room as one that has sound when any of its Altos has it") {
  CHECK(RoomJSON::read("two.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}, {\"label\": \"Two\", \"playsAudioDAC\": true, \"drive0\": null}]}").hasSound());
  CHECK_FALSE(RoomJSON::read("two.json", "{\"machines\": [{\"label\": \"One\", \"drive0\": null}, {\"label\": \"Two\", \"drive0\": null}]}").hasSound());
}

TEST_CASE("RoomJSON gives each machine of a room its own ROMs or those of Xerox, as it says") {
  const Room room = RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"Sieve\", \"roms\": \"roms/sieve\", \"drive0\": null}, {\"label\": \"Xerox\", \"drive0\": null}]}");
  CHECK(room.machine(0).run().roms() == "roms/sieve");
  CHECK_FALSE(room.machine(1).run().hasOwnROMs());
  CHECK_THROWS_WITH_AS(RoomJSON::read("x.json", "{\"machines\": [{\"label\": \"One\", \"roms\": \"sieve\", \"drive0\": null}]}"),
                       "machine 1 of the room x.json says roms \"sieve\": it is \"roms/\" and the name of a folder there, of letters, digits, - and _, or null", std::invalid_argument);
}

#include "doctest.h"

#include "HostAddress.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomLane.hpp"
#include "RunTopic.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "room/RoomCatalogue.hpp"

#include <map>
#include <set>
#include <string>
#include <vector>


TEST_CASE("The web's rooms connect their Altos with the room's cable, but for the three Smalltalks side by side") {
  std::vector<std::string> withNoCable;
  for (const std::string& file : RunFolderFiles(CommittedRuns::roomFolder()).fileNames()) {
    const std::vector<RoomLane> lanes = WebRooms::room(file).lanes();
    if (lanes.size() != 1 || !lanes[0].isOnTheRoomCable()) {
      withNoCable.push_back(file);
    }
  }
  CHECK(withNoCable == std::vector<std::string>{ "smalltalks.json" });
}

TEST_CASE("The web's Smalltalk room puts Smalltalk-72 on an Alto I, Smalltalk-76 on an Alto II XM and Smalltalk-80 on an Alto II XM with the 3K control RAM side by side") {
  const Room room = WebRooms::room("smalltalks.json");
  REQUIRE(room.size() == 3);
  CHECK(room.machine(0).label() == "Alto I: Smalltalk-72 Animation System");
  CHECK(room.machine(0).run().drive0() == "contralto2/Disks/animation.dsk");
  CHECK(room.machine(0).run().systemName() == "Alto I");
  CHECK(room.machine(1).label() == "Alto II XM: Smalltalk-76");
  CHECK(room.machine(1).run().drive0() == "contralto2/Disks/xmsmall.dsk");
  CHECK(room.machine(1).run().systemName() == "Alto II XM");
  CHECK(room.machine(2).label() == "Alto II XM: Smalltalk-80");
  CHECK(room.machine(2).run().drive0() == "disks/diablo/good/maststlk.dsk");
  CHECK(room.machine(2).run().systemName() == "Alto II XM");
  CHECK(room.machine(2).run().controlRAM() == "3K");
}

TEST_CASE("The web's time-server room puts the Mesa Alto Gateway, with the 3K control RAM its image needs, and the diagnostics disk on an Alto II XM each, on the room's cable as host 1, the host its NewGateway.txt says, and station 101") {
  const Room room = WebRooms::room("time-server.json");
  REQUIRE(room.size() == 2);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway.dsk44");
  CHECK(room.machine(0).run().controlRAM() == "3K");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "contralto2/Disks/diag.dsk");
  CHECK(room.machine(1).run().hostAddress() == 0101);
}

TEST_CASE("The web's time-server room names one snapshot, the room once UseCurrent! was clicked at the Gateway, and its help says the one command left, SetTime at station 101 (rooms/time-server.json)") {
  const Room room = WebRooms::room("time-server.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/time-server.snapshot");
  CHECK(room.snapshots()[0].help().find("UseCurrent!") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("On station 101 type `SetTime`") != std::string::npos);
}

TEST_CASE("The web's network-names room puts the Mesa Alto Gateway, the host 1 of its NewGateway.txt, and two Alto IIs on the diagnostics disk on the room's cable, as the hosts its Pup-Network.txt names Alan, 101, and Adele, 102") {
  const Room room = WebRooms::room("network-names.json");
  REQUIRE(room.size() == 3);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway.dsk44");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "contralto2/Disks/diag.dsk");
  CHECK(room.machine(1).run().hostAddress() == 0101);
  CHECK(room.machine(2).run().drive0() == "contralto2/Disks/diag.dsk");
  CHECK(room.machine(2).run().hostAddress() == 0102);
}

TEST_CASE("The web's network-netexec room puts the Mesa Alto Gateway, the boot server at host 1, on its pack that turns the display off, and an Alto II on the diagnostics disk, whose Executive has NetExec, on the room's cable as station 101") {
  const Room room = WebRooms::room("network-netexec.json");
  REQUIRE(room.size() == 2);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway-display-off.dsk44");
  CHECK(room.machine(0).run().controlRAM() == "3K");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "contralto2/Disks/diag.dsk");
  CHECK(room.machine(1).run().hostAddress() == 0101);
}

TEST_CASE("The web's network-mail room can start from a snapshot with its servers in operation and Laurel open for both, and its help says to write the letter as Alan") {
  const Room room = WebRooms::room("network-mail.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-mail.snapshot");
  CHECK(room.snapshots()[0].help().find("On Alan click New form") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("Click CopiesTo with YELLOW and type `d`, to delete it") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("On Adele click New mail") != std::string::npos);
}

TEST_CASE("The web's network-netexec room can start from a snapshot with its Gateway in operation, and its help says to start NetExec at station 101 (rooms/network-netexec.json)") {
  const Room room = WebRooms::room("network-netexec.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-netexec.snapshot");
  CHECK(room.snapshots()[0].help().find("On station 101 type `NetExec`") != std::string::npos);
}

TEST_CASE("The web's network-messenger room puts the Mesa Alto Gateway, on its pack that turns the display off, and two Alto IIs on the room's cable, Alan, 101, on the diagnostics disk, and Adele, 102, on the one whose user.cm starts Messenger when somebody calls") {
  const Room room = WebRooms::room("network-messenger.json");
  REQUIRE(room.size() == 3);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway-display-off.dsk44");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "contralto2/Disks/diag.dsk");
  CHECK(room.machine(1).run().hostAddress() == 0101);
  CHECK(room.machine(2).run().drive0() == "disks/diablo/good/messenger.dsk");
  CHECK(room.machine(2).run().hostAddress() == 0102);
}

TEST_CASE("The web's network-etherwatch room puts two Alto IIs on the games disk, which has Maze War, and a third one on the diagnostics disk, which has EtherWatch, on the room's cable as stations 101, 102 and 103") {
  const Room room = WebRooms::room("network-etherwatch.json");
  REQUIRE(room.size() == 3);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/allgames.dsk");
  CHECK(room.machine(0).run().hostAddress() == 0101);
  CHECK(room.machine(1).run().drive0() == "disks/diablo/good/allgames.dsk");
  CHECK(room.machine(1).run().hostAddress() == 0102);
  CHECK(room.machine(2).run().drive0() == "contralto2/Disks/diag.dsk");
  CHECK(room.machine(2).run().hostAddress() == 0103);
}

TEST_CASE("The web's network-mail room puts the Mesa Alto Gateway, the IFS file server at host 3, Ivy, whose mail server the Gateway's Pup-Network.txt names PA, the registry of Laurel's users, and two Alto IIs on the non-programmers' disk, which has Laurel, as the hosts it names Alan and Adele, on the room's cable") {
  const Room room = WebRooms::room("network-mail.json");
  REQUIRE(room.size() == 4);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway.dsk44");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "disks/diablo/good/IFS.dsk");
  CHECK(room.machine(1).run().hostAddress() == 3);
  CHECK(room.machine(2).run().drive0() == "contralto2/Disks/nonprog.dsk");
  CHECK(room.machine(2).run().hostAddress() == 0101);
  CHECK(room.machine(3).run().drive0() == "contralto2/Disks/nonprog.dsk");
  CHECK(room.machine(3).run().hostAddress() == 0102);
}

TEST_CASE("The web's network-poppy room puts the Gateway, which knows the name Ivy, the IFS file server Ivy, whose pack has the documents of Poppy, and two Alto IIs with Poppy, Alan's and Adele's, on the room's cable") {
  const Room room = WebRooms::room("network-poppy.json");
  REQUIRE(room.size() == 4);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway.dsk44");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "disks/diablo/good/IFS.dsk");
  CHECK(room.machine(1).run().hostAddress() == 3);
  CHECK(room.machine(2).run().drive0() == "disks/diablo/good/poppy.dsk");
  CHECK(room.machine(2).run().hostAddress() == 0101);
  CHECK(room.machine(3).run().drive0() == "disks/diablo/good/poppy.dsk");
  CHECK(room.machine(3).run().hostAddress() == 0102);
}

TEST_CASE("The web's network-photos room puts the IFS file server Ivy, whose pack has the photographs, and an Alto II with the boot files, one of them ShowAIS, on the room's cable") {
  const Room room = WebRooms::room("network-photos.json");
  REQUIRE(room.size() == 2);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/IFS.dsk");
  CHECK(room.machine(0).run().hostAddress() == 3);
  CHECK(room.machine(1).run().drive0() == "disks/diablo/good/alto-boots.dsk44");
  CHECK(room.machine(1).run().hostAddress() == 0101);
}

TEST_CASE("Of the web rooms only the one of TeX says that it is a backport, in part, as its run does") {
  const RunFolderFiles               folder(CommittedRuns::roomFolder());
  const RoomCatalogue                catalogue(&folder);
  std::map<std::string, std::string> labels;
  for (int index = 0; index < catalogue.size(); index++) {
    if (!catalogue.room(index).backportLabel().empty()) {
      labels[catalogue.file(index)] = catalogue.room(index).backportLabel();
    }
  }
  CHECK(labels == std::map<std::string, std::string>{{"network-tex.json", "Partial backport"}});
}

static const std::map<std::string, std::set<std::string>> ROOMS_ABOUT = {
  {"smalltalk", {"network-smalltalk-ftp.json", "smalltalks.json"}},
  {"games", {"network-battleship.json", "network-chess.json", "network-etherwatch.json", "network-go.json", "network-maze-war.json", "network-trek.json"}},
  {"demos", {}},
  {"office", {"network-bravo-print.json", "network-ledger.json", "network-mail.json", "network-poppy.json", "network-print.json", "network-tex.json"}},
  {"network", {"network-battleship.json", "network-bravo-print.json", "network-chat.json", "network-chess.json", "network-etherwatch.json", "network-go.json", "network-ledger.json", "network-mail.json", "network-maze-war.json", "network-messenger.json", "network-names.json", "network-netexec.json", "network-photos.json", "network-poppy.json", "network-print.json", "network-smalltalk-ftp.json", "network-teleswat.json", "network-tex.json", "network-trek.json", "time-server.json", "two-stations.json"}},
  {"programming", {"network-smalltalk-ftp.json", "network-teleswat.json", "smalltalks.json"}},
  {"tests", {}},
  {"system", {}}
};

static std::set<std::string> roomsAbout(const std::string& topic) {
  const RunFolderFiles  folder(CommittedRuns::roomFolder());
  const RoomCatalogue   catalogue(&folder);
  std::set<std::string> rooms;
  for (int index = 0; index < catalogue.size(); index++) {
    if (catalogue.room(index).isAbout(topic)) {
      rooms.insert(catalogue.file(index));
    }
  }
  return rooms;
}

TEST_CASE("Each web room says its topics, at least one: several when it is about several things") {
  const std::vector<RunTopic> topics = RunTopic::all();
  REQUIRE(topics.size() == ROOMS_ABOUT.size());
  for (size_t index = 0; index < topics.size(); index++) {
    INFO(topics[index].name());
    CHECK(roomsAbout(topics[index].name()) == ROOMS_ABOUT.at(topics[index].name()));
  }
  const RunFolderFiles folder(CommittedRuns::roomFolder());
  const RoomCatalogue  catalogue(&folder);
  for (int index = 0; index < catalogue.size(); index++) {
    INFO(catalogue.file(index));
    CHECK_FALSE(catalogue.room(index).topics().empty());
  }
}

TEST_CASE("The web rooms featured are the ones chosen for the Highlights of the lobby") {
  const RunFolderFiles  folder(CommittedRuns::roomFolder());
  const RoomCatalogue   catalogue(&folder);
  std::set<std::string> featured;
  for (int index = 0; index < catalogue.size(); index++) {
    if (catalogue.room(index).featured()) {
      featured.insert(catalogue.file(index));
    }
  }
  CHECK(featured == std::set<std::string>{"network-bravo-print.json", "network-chat.json", "network-mail.json", "network-maze-war.json", "network-teleswat.json", "network-trek.json", "smalltalks.json"});
}

TEST_CASE("A web room says its topics once, for all its Altos: the lobby does not read those of a machine") {
  const RunFolderFiles folder(CommittedRuns::roomFolder());
  const RoomCatalogue  catalogue(&folder);
  for (int index = 0; index < catalogue.size(); index++) {
    for (int machine = 0; machine < catalogue.room(index).size(); machine++) {
      INFO(catalogue.file(index));
      CHECK(catalogue.room(index).machine(machine).run().topics().empty());
    }
  }
}

TEST_CASE("Every web room is a room file that RoomJSON reads") {
  const RunFolderFiles           roomFolder(CommittedRuns::roomFolder());
  const std::vector<std::string> fileNames = roomFolder.fileNames();
  REQUIRE(fileNames.size() > 0);
  for (size_t index = 0; index < fileNames.size(); index++) {
    INFO(fileNames[index]);
    CHECK(RoomJSON::read(fileNames[index], roomFolder.text(fileNames[index])).size() > 0);
  }
}

TEST_CASE("Every web room says in its help what to do with it") {
  const RunFolderFiles           roomFolder(CommittedRuns::roomFolder());
  const std::vector<std::string> fileNames = roomFolder.fileNames();
  for (size_t index = 0; index < fileNames.size(); index++) {
    INFO(fileNames[index]);
    CHECK_FALSE(RoomJSON::read(fileNames[index], roomFolder.text(fileNames[index])).help().empty());
  }
}

static std::vector<std::string> typedBy(const RoomMachine& machine) {
  std::vector<std::string> typed;
  for (const RunCommand& command : machine.run().commands()) {
    typed.push_back(command.typed());
  }
  return typed;
}

TEST_CASE("The web's Smalltalk room gives its Smalltalk-80 its start and two things to ask it as commands (rooms/smalltalks.json)") {
  const Room room = WebRooms::room("smalltalks.json");
  REQUIRE(room.size() == 3);
  CHECK(typedBy(room.machine(2)) == std::vector<std::string>{ "altost80 altost80feb8.im\r", "3+4\r", "100 factorial\r" });
}

TEST_CASE("The web's two-stations room labels each station with its host address first, and gives station 101 the steps of its FTP demo as commands, in their order, and station 102 Ftp (rooms/two-stations.json; c-room-cable demo)") {
  const Room room = WebRooms::room("two-stations.json");
  REQUIRE(room.size() == 2);
  for (int station = 0; station < room.size(); station++) {
    INFO(room.machine(station).label());
    CHECK(room.machine(station).label().rfind(HostAddress::textOf(room.machine(station).run().hostAddress()) + " ", 0) == 0);
  }
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Delete DIAG.CM\r", "Ftp\r", "102#\r", "Retrieve DIAG.CM\r", "Quit\r", "Type DIAG.CM\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "Ftp\r" });
}

TEST_CASE("The web's network-names room gives Alan the steps of its demo as commands, in their order, and Adele Ftp, and says in the help of each what to do there (rooms/network-names.json)") {
  const Room room = WebRooms::room("network-names.json");
  REQUIRE(room.size() == 3);
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "Delete DIAG.CM\r", "Ftp\r", "Adele\r", "Retrieve DIAG.CM\r" });
  CHECK(typedBy(room.machine(2)) == std::vector<std::string>{ "Ftp\r" });
  CHECK(room.machine(1).run().help().find("`Adele`") != std::string::npos);
  CHECK(room.machine(2).run().help().find("`Ftp`") != std::string::npos);
}

TEST_CASE("The web's network-netexec room gives the Gateway its installation and its start as commands, and station 101 NetExec and the four programs its demo offers to load (rooms/network-netexec.json)") {
  const Room room = WebRooms::room("network-netexec.json");
  REQUIRE(room.size() == 2);
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Install\r", "museum\r", "Gateway\r", "RunMesa Gateway\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "NetExec\r", "Boggs\r", "Kal\r", "StarWars\r", "PinBall\r" });
}

TEST_CASE("The web's network-messenger room gives the Gateway its installation and its start as commands, Alan NetExec, Messenger and his message to Adele, and Adele the memory test that leaves her Alto asleep and her answer (rooms/network-messenger.json)") {
  const Room room = WebRooms::room("network-messenger.json");
  REQUIRE(room.size() == 3);
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Install\r", "museum\r", "Gateway\r", "RunMesa Gateway\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "NetExec\r", "Messenger\r", "Adele\r", "Alan\r", "The soup is ready.\r" });
  CHECK(typedBy(room.machine(2)) == std::vector<std::string>{ "BootFrom DMT.boot\r", "Alan\r", "Adele\r", "On my way.\r" });
}

TEST_CASE("The web's network-etherwatch room gives the players Maze War and their names as commands, and the observer EtherWatch and the first word to display, where a player's packet tells where they are (rooms/network-etherwatch.json)") {
  const Room room = WebRooms::room("network-etherwatch.json");
  REQUIRE(room.size() == 3);
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "mazewar\r", "Alice\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "mazewar\r", "Bob\r" });
  CHECK(typedBy(room.machine(2)) == std::vector<std::string>{ "EtherWatch\r", "12\r" });
}

TEST_CASE("The web's network-battleship room gives each station BattleShip and the address of the other, as its steps type them, station 101 the message of its demo too, and says in the help of each to type them (rooms/network-battleship.json)") {
  const Room room = WebRooms::twoStationsOnTheCable("network-battleship.json");
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "BattleShip\r", "102#\r", "Hello\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "BattleShip\r", "101#\r" });
  CHECK(room.machine(0).run().help().find("`102#`") != std::string::npos);
  CHECK(room.machine(1).run().help().find("`101#`") != std::string::npos);
}

TEST_CASE("The web's network-chess room gives each station Chess to start it, and says in the help of 101 the address of the other, to type by hand, as Chess loses letters typed as fast as a command (rooms/network-chess.json)") {
  const Room room = WebRooms::twoStationsOnTheCable("network-chess.json");
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Chess\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "Chess\r" });
  CHECK(room.machine(0).run().help().find("`102#`") != std::string::npos);
}

TEST_CASE("The web's network-go room gives each station Go, and 101 the address of the other and a message, as its steps type them (rooms/network-go.json)") {
  const Room room = WebRooms::twoStationsOnTheCable("network-go.json");
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Go9\r", "102#\r", "Hello\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "Go9\r" });
}

TEST_CASE("The web's network-bravo-print room gives station 101 Bravo on its manual and station 102 the print server as commands, and says in the help of 101 the keys of Hardcopy and the address of the printer, to type by hand once Bravo is ready (rooms/network-bravo-print.json)") {
  const Room room = WebRooms::twoStationsOnTheCable("network-bravo-print.json");
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Bravo/e\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "Spruce Server\r" });
  CHECK(room.machine(0).run().help().find("`h`, `@`, `102#`, Esc and Return") != std::string::npos);
}

TEST_CASE("The web's network-ledger room gives station 101 the checks, Ledger, the names of its two files and Empress as commands, and station 102 the print server, and says in the help of 101 the letters of Ledger, to type by hand (rooms/network-ledger.json)") {
  const Room room = WebRooms::twoStationsOnTheCable("network-ledger.json");
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Type Home.data\r", "Mesa Ledger\r", "Home.data\r", "Home.press\r", "Empress Home.press\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "Spruce Server\r" });
  CHECK(room.machine(0).run().help().find("`p`") != std::string::npos);
  CHECK(room.machine(0).run().help().find("answer `n`") != std::string::npos);
}

TEST_CASE("The web's network-tex room gives station 101 the steps of TeX, from its start to the pages sent to the printer, and station 102 the print server as commands (rooms/network-tex.json)") {
  const Room room = WebRooms::twoStationsOnTheCable("network-tex.json");
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Mesa.image Tex\r", "\\input demo\r", "\\input math\r", "I wrote this on an Alto, and $a^2+b^2=c^2$.\\par\\vfill\\eject\r", "\\end\r", "Empress 102'#/H demo.press\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "Spruce Server\r" });
}

TEST_CASE("The web's network-mail room gives each Alto the steps of its mail demo as commands, in their order: the Gateway its installation and its start, Ivy a date near 1984 and IFS, and Alan and Adele their Login and Laurel (rooms/network-mail.json)") {
  const Room room = WebRooms::room("network-mail.json");
  REQUIRE(room.size() == 4);
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Install\r", "museum\r", "Gateway\r", "RunMesa Gateway\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "SetTime/mz\r", "22-Dec-84 12:00\r", "-1\r", "IFS\r" });
  CHECK(typedBy(room.machine(2)) == std::vector<std::string>{ "Login\r", "Alan\r", "alto\r", "Laurel\r" });
  CHECK(typedBy(room.machine(3)) == std::vector<std::string>{ "Login\r", "Adele\r", "alto\r", "Laurel\r" });
}

TEST_CASE("The web's network-poppy room gives each Alto the steps of its demo as commands, in their order: Alan and Adele sign in, start Poppy and store on Ivy the index with their links (rooms/network-poppy.json)") {
  const Room room = WebRooms::room("network-poppy.json");
  REQUIRE(room.size() == 4);
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "Install\r", "museum\r", "Gateway\r", "RunMesa Gateway\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "SetTime/mz\r", "22-Dec-84 12:00\r", "-1\r", "IFS\r" });
  CHECK(typedBy(room.machine(2)) == std::vector<std::string>{ "Login\r", "Alan\r", "alto\r", "RunMesa Poppy.image\r", "Ftp Ivy Login/c Alan alto Store/s IvyPoppyDocumentation.Root$+ <Poppy>Documentation.Root+\r" });
  CHECK(typedBy(room.machine(3)) == std::vector<std::string>{ "Login\r", "Adele\r", "alto\r", "RunMesa Poppy.image\r", "Ftp Ivy Login/c Adele alto Store/s IvyPoppyDocumentation.Root$+ <Poppy>Documentation.Root+\r" });
}

TEST_CASE("The web's network-photos room gives each Alto the steps of its demo as commands, in their order: Ivy a date near 1984 and IFS, and Alan ShowAIS, his connection to Ivy and the names of the photographs (rooms/network-photos.json)") {
  const Room room = WebRooms::room("network-photos.json");
  REQUIRE(room.size() == 2);
  CHECK(typedBy(room.machine(0)) == std::vector<std::string>{ "SetTime/mz\r", "22-Dec-84 12:00\r", "-1\r", "IFS\r" });
  CHECK(typedBy(room.machine(1)) == std::vector<std::string>{ "BootFrom ShowAIS.boot\r", "3#\r", "Alan\r", "alto\r", "<AIS>reducedparc.ais\r", "<AIS>Baboon-green.ais\r", "<AIS>Peppers-green.ais\r", "<AIS>Milk-green.ais\r", "<AIS>uscmoon.ais\r", "<AIS>parc.ais\r" });
}

TEST_CASE("The web's rooms with the server Ivy say in their help the scripts that make the disks they need, as Ivy's comes in no archive: fetch-resources.sh and then build-ivy-pack.sh, before their first step") {
  for (const char* file : { "network-mail.json", "network-photos.json", "network-poppy.json" }) {
    INFO(file);
    const std::string help      = WebRooms::room(file).help();
    const size_t      fetch     = help.find("`./fetch-resources.sh`");
    const size_t      build     = help.find("`./build-ivy-pack.sh`");
    const size_t      firstStep = help.find("1. ");
    REQUIRE(fetch != std::string::npos);
    REQUIRE(build != std::string::npos);
    CHECK(fetch < build);
    CHECK(build < firstStep);
  }
}

TEST_CASE("The web's network-poppy room can start from a snapshot with its servers in operation and Poppy open for both, and its help says to click Info, to add a link and to share it") {
  const Room room = WebRooms::room("network-poppy.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-poppy.snapshot");
  CHECK(room.snapshots()[0].help().find("On Alan click Info with RED") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("click Directories, which has a line about fonts, and then AsHere") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("On Adele, only now, click Info with RED") != std::string::npos);
}

TEST_CASE("The web's Smalltalk room can start from a snapshot with the three Smalltalks open, and its help says one thing to do in each") {
  const Room room = WebRooms::room("smalltalks.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/smalltalks.snapshot");
  CHECK(room.snapshots()[0].help().find("`for i to 4 (@ turn 90 go 100)`") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("press RED at a corner, drag and release, and the rectangle inverts") != std::string::npos);
  CHECK(room.snapshots()[0].help().find("`3+4` is written and selected") != std::string::npos);
}

#include "doctest.h"

#include "HostAddress.hpp"
#include "Room.hpp"
#include "RoomJSON.hpp"
#include "RoomLane.hpp"
#include "RunJSON.hpp"
#include "RunTopic.hpp"
#include "demos/CommittedRuns.hpp"
#include "demos/WebRooms.hpp"
#include "files/RunFolderFiles.hpp"
#include "room/RoomCatalogue.hpp"

#include <map>
#include <set>
#include <string>
#include <vector>


static int altosOffTheCable(const Room& room) {
  int off = 0;
  for (int machine = 0; machine < room.size(); machine++) {
    off += room.machine(machine).isOnTheRoomCable() ? 0 : 1;
  }
  return off;
}

TEST_CASE("The web's rooms connect all their Altos with the room's cable, but for the four Smalltalks side by side and the Gypsy of the office, which works alone") {
  std::map<std::string, int> offTheCable;
  for (const std::string& file : RunFolderFiles(CommittedRuns::roomFolder()).fileNames()) {
    const int off = altosOffTheCable(WebRooms::room(file));
    if (off > 0) {
      offTheCable[file] = off;
    }
  }
  CHECK(offTheCable == std::map<std::string, int>{ { "network-office.json", 1 }, { "smalltalks.json", 4 } });
}

TEST_CASE("The web's Smalltalk room puts Smalltalk-72 on an Alto I, Smalltalk-74 and Smalltalk-76 on an Alto II XM each and Smalltalk-80 on an Alto II XM with the 3K control RAM side by side") {
  const Room room = WebRooms::room("smalltalks.json");
  REQUIRE(room.size() == 4);
  CHECK(room.machine(0).label() == "Alto I: Smalltalk-72 Animation System");
  CHECK(room.machine(0).run().drive0() == "contralto2/Disks/animation.dsk");
  CHECK(room.machine(0).run().systemName() == "Alto I");
  CHECK(room.machine(1).label() == "Alto II XM: Smalltalk-74");
  CHECK(room.machine(1).run().drive0() == "disks/diablo/repaired/st76boot.dsk");
  CHECK(room.machine(1).run().systemName() == "Alto II XM");
  CHECK(room.machine(2).label() == "Alto II XM: Smalltalk-76");
  CHECK(room.machine(2).run().drive0() == "contralto2/Disks/xmsmall.dsk");
  CHECK(room.machine(2).run().systemName() == "Alto II XM");
  CHECK(room.machine(3).label() == "Alto II XM: Smalltalk-80");
  CHECK(room.machine(3).run().drive0() == "disks/diablo/good/maststlk.dsk");
  CHECK(room.machine(3).run().systemName() == "Alto II XM");
  CHECK(room.machine(3).run().controlRAM() == "3K");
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

TEST_CASE("The web's time-server room names one snapshot, the room once UseCurrent! was clicked at the Gateway, and its help says so (rooms/time-server.json)") {
  const Room room = WebRooms::room("time-server.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/time-server.snapshot");
  CHECK(room.snapshots()[0].help().find("UseCurrent!") != std::string::npos);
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

TEST_CASE("The web's network-new-alto room puts the Mesa Alto Gateway, on its pack that knows the name Indigo, the IFS file server Indigo, host 3, and an Alto II with an empty disk, station 101, switched on with Backspace and the quote held, on the room's cable") {
  const Room room = WebRooms::room("network-new-alto.json");
  REQUIRE(room.size() == 3);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway-indigo.dsk44");
  CHECK(room.machine(0).run().controlRAM() == "3K");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "disks/diablo/good/IFS.dsk");
  CHECK(room.machine(1).run().tridents()[0] == "disks/trident/indigo.dsk300");
  CHECK(room.machine(1).run().hostAddress() == 3);
  CHECK(room.machine(2).run().drive0() == "disks/diablo/good/blank.dsk");
  CHECK(room.machine(2).run().hostAddress() == 0101);
  CHECK(room.machine(2).run().bootKeys() == std::vector<std::string>{ "BS", "QUOTE" });
}

TEST_CASE("The web's network-new-alto room can start from a snapshot with its servers in operation and the new Alto at NetExec") {
  const Room room = WebRooms::room("network-new-alto.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-new-alto.snapshot");
}

TEST_CASE("The web's network-mail room can start from a snapshot with its servers in operation and Laurel open for both") {
  const Room room = WebRooms::room("network-mail.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-mail.snapshot");
}

TEST_CASE("The web's network-office room can start from two snapshots: one with its servers in operation, Laurel open for both and Gypsy at its File Cabinet, and another with its Altos at work, with nothing to type") {
  const Room room = WebRooms::room("network-office.json");
  REQUIRE(room.snapshots().size() == 2);
  CHECK(room.snapshots()[0].file() == "snapshots/network-office.snapshot");
  CHECK(room.snapshots()[1].file() == "snapshots/network-office-busy.snapshot");
}

TEST_CASE("The web's network-netexec room can start from a snapshot with its Gateway in operation (rooms/network-netexec.json)") {
  const Room room = WebRooms::room("network-netexec.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-netexec.snapshot");
}

TEST_CASE("The web's network-control room can start from a snapshot with its Gateway in operation (rooms/network-control.json)") {
  const Room room = WebRooms::room("network-control.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-control.snapshot");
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

TEST_CASE("The web's network-control room puts the Mesa Alto Gateway, host 1, and two Alto IIs with GateControl and PupWatch, on the room's cable as stations 101 and 102") {
  const Room room = WebRooms::room("network-control.json");
  REQUIRE(room.size() == 3);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway.dsk44");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "disks/diablo/good/network-watch.dsk");
  CHECK(room.machine(1).run().hostAddress() == 0101);
  CHECK(room.machine(2).run().drive0() == "disks/diablo/good/network-watch.dsk");
  CHECK(room.machine(2).run().hostAddress() == 0102);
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

TEST_CASE("The web's network-office room puts the Gateway, Ivy on its Trident, Alan's and Adele's Altos with Laurel and a loudspeaker, and the print server with its two Diablos and its Dover on the room's cable, and beside them Gypsy, on an Alto I with a HyType and no cable") {
  const Room room = WebRooms::room("network-office.json");
  REQUIRE(room.size() == 6);
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway.dsk44");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().tridents()[0] == "disks/trident/ivy.dsk300");
  CHECK(room.machine(1).run().hostAddress() == 3);
  for (int station = 2; station < 4; station++) {
    CHECK(room.machine(station).run().drive0() == "disks/diablo/good/office.dsk");
    CHECK(room.machine(station).run().hasLoudspeaker());
    CHECK(room.machine(station).run().hostAddress() == 0101 + station - 2);
  }
  CHECK(room.machine(4).run().drive1() == "disks/diablo/good/spruce-server-2.dsk");
  CHECK(room.machine(4).run().printsOnDover());
  CHECK(room.machine(4).run().hostAddress() == 4);
  CHECK(room.machine(5).run().systemName() == "Alto I");
  CHECK(room.machine(5).run().printsOnHyType());
  CHECK_FALSE(room.machine(5).isOnTheRoomCable());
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
    if (!catalogue.room(index).cardLabel().empty()) {
      labels[catalogue.file(index)] = catalogue.room(index).cardLabel();
    }
  }
  CHECK(labels == std::map<std::string, std::string>{{"network-tex.json", "Partial backport"}});
}

static const std::map<std::string, std::set<std::string>> ROOMS_ABOUT = {
  {"smalltalk", {"network-smalltalk-ftp.json", "smalltalks.json"}},
  {"games", {"network-battleship.json", "network-chess.json", "network-etherwatch.json", "network-go.json", "network-maze-war.json", "network-trek.json"}},
  {"demos", {}},
  {"office", {"network-bravo-print.json", "network-grapevine-mail.json", "network-ledger.json", "network-mail.json", "network-office.json", "network-poppy.json", "network-print.json", "network-telesil.json", "network-tex.json"}},
  {"network", {"network-battleship.json", "network-bravo-print.json", "network-chat.json", "network-chess.json", "network-control.json", "network-etherwatch.json", "network-go.json", "network-grapevine.json", "network-grapevine-mail.json", "network-ledger.json", "network-mail.json", "network-maze-war.json", "network-messenger.json", "network-names.json", "network-netexec.json", "network-new-alto.json", "network-office.json", "network-photos.json", "network-poppy.json", "network-print.json", "network-smalltalk-ftp.json", "network-telesil.json", "network-teleswat.json", "network-tex.json", "network-trek.json", "time-server.json", "two-stations.json"}},
  {"programming", {"network-smalltalk-ftp.json", "network-teleswat.json", "smalltalks.json"}},
  {"chips", {}},
  {"tests", {}},
  {"system", {"network-new-alto.json"}},
  {"modern", {}}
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

TEST_CASE("A web room is about what is modern, and about nothing else, exactly when its label says so, as a run") {
  const RunFolderFiles folder(CommittedRuns::roomFolder());
  const RoomCatalogue  catalogue(&folder);
  for (int index = 0; index < catalogue.size(); index++) {
    INFO(catalogue.file(index));
    const bool isLabelledModern = catalogue.room(index).cardLabel().rfind("Modern", 0) == 0;
    CHECK(catalogue.room(index).isAbout("modern") == isLabelledModern);
    CHECK((!isLabelledModern || catalogue.room(index).topics().size() == 1));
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
  CHECK(featured == std::set<std::string>{"network-bravo-print.json", "network-chat.json", "network-mail.json", "network-maze-war.json", "network-office.json", "network-teleswat.json", "network-trek.json", "smalltalks.json"});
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
  REQUIRE(room.size() == 4);
  CHECK(typedBy(room.machine(3)) == std::vector<std::string>{ "altost80 altost80feb8.im\r", "3+4\r", "100 factorial\r" });
}

TEST_CASE("The web's two-stations room labels each station with its host address first (rooms/two-stations.json)") {
  const Room room = WebRooms::room("two-stations.json");
  REQUIRE(room.size() == 2);
  for (int station = 0; station < room.size(); station++) {
    INFO(room.machine(station).label());
    CHECK(room.machine(station).label().rfind(HostAddress::textOf(room.machine(station).run().hostAddress()) + " ", 0) == 0);
  }
}

TEST_CASE("The web's network-chess room says in the help of 101 the address of the other, which goes with no Return (rooms/network-chess.json)") {
  const Room room = WebRooms::twoStationsOnTheCable("network-chess.json");
  CHECK(room.machine(0).run().help().find("`102#`") != std::string::npos);
}

TEST_CASE("The web's network-bravo-print room says in the help of 101 the keys of Hardcopy and the address of the printer, to type by hand once Bravo is ready (rooms/network-bravo-print.json)") {
  const Room room = WebRooms::twoStationsOnTheCable("network-bravo-print.json");
  CHECK(room.machine(0).run().help().find("`h`, `@`, `102#`, Esc and Return") != std::string::npos);
}

TEST_CASE("The web's network-ledger room says in the help of 101 the letters of Ledger, to type by hand (rooms/network-ledger.json)") {
  const Room room = WebRooms::twoStationsOnTheCable("network-ledger.json");
  CHECK(room.machine(0).run().help().find("`p`") != std::string::npos);
  CHECK(room.machine(0).run().help().find("answer `n`") != std::string::npos);
}

TEST_CASE("The web's rooms with the server Ivy say in their help the scripts that make the disks they need, as Ivy's comes in no archive: fetch-resources.sh and then build-ivy-pack.sh, before their first step") {
  for (const char* file : { "network-mail.json", "network-office.json", "network-photos.json", "network-poppy.json" }) {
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

TEST_CASE("The web's network-poppy room can start from a snapshot with its servers in operation and Poppy open for both") {
  const Room room = WebRooms::room("network-poppy.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-poppy.snapshot");
}

TEST_CASE("The web's network-telesil room puts two Alto IIs with TeleSil, with the 3K control RAM its Mesa needs, on the room's cable as stations 101 and 102, and says that TeleSil is adapted") {
  const Room room = WebRooms::twoStationsOnTheCable("network-telesil.json");
  for (int machine = 0; machine < room.size(); machine++) {
    CHECK(room.machine(machine).run().drive0() == "disks/diablo/telesil.dsk44");
    CHECK(room.machine(machine).run().controlRAM() == "3K");
  }
  CHECK(room.description().find("It is an adaptation of ours") != std::string::npos);
}

TEST_CASE("The web's network-telesil room can start from a snapshot with its two Altos connected") {
  const Room room = WebRooms::room("network-telesil.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-telesil.snapshot");
}

TEST_CASE("The web's network-grapevine room puts on the room's cable the Mesa Alto Gateway of net 14, two servers of Grapevine, Chelois with the registry of PARC and Aurora with none yet, at the addresses 41 and 2, with the 3K control RAM their Mesa needs, and an Alto II with Chat") {
  const Room room = WebRooms::room("network-grapevine.json");
  REQUIRE(room.size() == 4);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway-net-14.dsk44");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "disks/diablo/good/grapevine-dp0.dsk");
  CHECK(room.machine(1).run().drive1() == "disks/diablo/good/grapevine-dp1.dsk");
  CHECK(room.machine(1).run().controlRAM() == "3K");
  CHECK(room.machine(1).run().hostAddress() == 041);
  CHECK(room.machine(2).run().drive0() == "disks/diablo/good/grapevine-new-dp0.dsk");
  CHECK(room.machine(2).run().drive1() == "disks/diablo/good/grapevine-dp1.dsk");
  CHECK(room.machine(2).run().controlRAM() == "3K");
  CHECK(room.machine(2).run().hostAddress() == 2);
  CHECK(room.machine(3).run().drive0() == "contralto2/Disks/nonprog.dsk");
  CHECK(room.machine(3).run().hostAddress() == 0101);
}

TEST_CASE("The web's network-grapevine room gives Chelois the order that deletes the damaged file of its mailboxes before the one that starts it, which makes the file again") {
  const std::vector<std::string> typed = typedBy(WebRooms::room("network-grapevine.json").machine(1));
  REQUIRE(typed.size() >= 2);
  CHECK(typed[0] == "Delete MBX.mailboxes\r");
  CHECK(typed[1] == "@Server.cm@\r");
}

TEST_CASE("The web's network-grapevine room can start from a snapshot with both servers running") {
  const Room room = WebRooms::room("network-grapevine.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-grapevine-repaired.snapshot");
}

TEST_CASE("The web's network-grapevine-mail room puts on the room's cable the Mesa Alto Gateway of net 14, a server of Grapevine at the address 2 and two Altos with Laurel 6.1, stations 101 and 102, all with the 3K control RAM their Mesa needs") {
  const Room room = WebRooms::room("network-grapevine-mail.json");
  REQUIRE(room.size() == 4);
  REQUIRE(room.lanes().size() == 1);
  CHECK(room.lanes()[0].isOnTheRoomCable());
  for (int machine = 0; machine < room.size(); machine++) {
    CHECK(room.machine(machine).run().controlRAM() == "3K");
  }
  CHECK(room.machine(0).run().drive0() == "disks/diablo/good/gateway-net-14.dsk44");
  CHECK(room.machine(0).run().hostAddress() == 1);
  CHECK(room.machine(1).run().drive0() == "disks/diablo/good/grapevine-first-dp0.dsk");
  CHECK(room.machine(1).run().drive1() == "disks/diablo/good/grapevine-dp1.dsk");
  CHECK(room.machine(1).run().hostAddress() == 2);
  CHECK(room.machine(2).run().drive0() == "disks/diablo/good/laurel-grapevine.dsk");
  CHECK(room.machine(2).run().hostAddress() == 0101);
  CHECK(room.machine(3).run().drive0() == "disks/diablo/good/laurel-grapevine.dsk");
  CHECK(room.machine(3).run().hostAddress() == 0102);
}

TEST_CASE("The web's network-grapevine-mail room can start from a snapshot with Aurora running and Laurel open for the visitor and the curator") {
  const Room room = WebRooms::room("network-grapevine-mail.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/network-grapevine-mail.snapshot");
}

TEST_CASE("The web's Smalltalk room can start from a snapshot with the four Smalltalks open and the menu of Smalltalk-74 repaired, and its help says whose the repair is") {
  const Room room = WebRooms::room("smalltalks.json");
  REQUIRE(room.snapshots().size() == 1);
  CHECK(room.snapshots()[0].file() == "snapshots/four-smalltalks-repaired.snapshot");
  CHECK(room.snapshots()[0].help().find("the repair that Dan Ingalls found") != std::string::npos);
}

TEST_CASE("The Smalltalk-74 of the web's Smalltalk room has the help of the run smalltalk-74") {
  const RunFolderFiles runs(CommittedRuns::runFolder());
  const Room           alone(RunJSON::read("smalltalk-74.json", runs.text("smalltalk-74.json")));
  CHECK(WebRooms::room("smalltalks.json").machine(1).run().help() == alone.machine(0).run().help());
}

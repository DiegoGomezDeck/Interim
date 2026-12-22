#include "WebRooms.hpp"

#include "doctest.h"

#include "RoomJSON.hpp"
#include "RoomLane.hpp"
#include "RunCommand.hpp"
#include "acceptance/CommittedRuns.hpp"
#include "files/RunFolderFiles.hpp"

#include <stdexcept>


Room WebRooms::room(const std::string& file) {
  const RunFolderFiles roomFolder(CommittedRuns::roomFolder());
  return RoomJSON::read(file, roomFolder.text(file));
}

std::string WebRooms::typedBy(const RoomMachine& machine, const std::string& label) {
  for (const RunCommand& command : machine.run().commands()) {
    if (command.label() == label) {
      return command.typed();
    }
  }
  throw std::invalid_argument("the room gives " + machine.label() + " no command " + label);
}

Room WebRooms::twoStationsOnTheCable(const std::string& file) {
  const Room stations = room(file);
  REQUIRE(stations.size() == 2);
  REQUIRE(stations.lanes().size() == 1);
  REQUIRE(stations.lanes()[0].isOnTheRoomCable());
  CHECK(stations.machine(0).run().hostAddress() == 0101);
  CHECK(stations.machine(1).run().hostAddress() == 0102);
  return stations;
}

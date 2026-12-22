#include "WebRooms.hpp"

#include "RoomJSON.hpp"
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

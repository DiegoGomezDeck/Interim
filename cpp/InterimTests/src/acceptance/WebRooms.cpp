#include "WebRooms.hpp"

#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "RunCommand.hpp"
#include "files/RunFolderFiles.hpp"

#include <filesystem>
#include <stdexcept>


Room WebRooms::room(const std::string& file) {
  const std::filesystem::path webFolder = std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "Emscripten" / "InterimAppEmscripten" / "html";
  const RunFolderFiles        runFolder((webFolder / "runs").string());
  const RunCatalogue          catalogue(&runFolder);
  const RunFolderFiles        roomFolder((webFolder / "rooms").string());
  return Room::of(RoomJSON::read(file, roomFolder.text(file)), &catalogue);
}

std::string WebRooms::typedBy(const RoomMachine& machine, const std::string& label) {
  for (const RunCommand& command : machine.run().commands()) {
    if (command.label() == label) {
      return command.typed();
    }
  }
  throw std::invalid_argument("the room gives " + machine.label() + " no command " + label);
}

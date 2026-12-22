#include "WebRooms.hpp"

#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "files/RunFolderFiles.hpp"

#include <filesystem>


Room WebRooms::room(const std::string& file) {
  const std::filesystem::path webFolder = std::filesystem::path(__FILE__).parent_path() / ".." / ".." / ".." / ".." / "Emscripten" / "InterimAppEmscripten" / "html";
  const RunFolderFiles        runFolder((webFolder / "runs").string());
  const RunCatalogue          catalogue(&runFolder);
  const RunFolderFiles        roomFolder((webFolder / "rooms").string());
  return Room::of(RoomJSON::read(file, roomFolder.text(file)), &catalogue);
}

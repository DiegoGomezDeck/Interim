#include "RoomOperator.hpp"

#include "HeadlessRoom.hpp"
#include "OperatorScript.hpp"
#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "files/RunFolderFiles.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>


static const std::string USAGE     = "Usage: room-operator <restricted> <runs> <room.json> <script>\n";
static const size_t      ARGUMENTS = 4;

int RoomOperator::run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err) {
  if (arguments.size() != ARGUMENTS) {
    err << USAGE;
    return FAILURE;
  }
  try {
    const Room           room = roomOf(arguments[2], arguments[1]);
    const OperatorScript script(textOf(arguments[3]));
    HeadlessRoom         running(room, arguments[0], out);
    script.performOn(&running);
    return SUCCESS;
  }
  catch (const std::exception& exception) {
    err << "room-operator: " << exception.what() << "\n";
    return FAILURE;
  }
}

std::string RoomOperator::textOf(const std::string& path) {
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("cannot read " + path);
  }
  return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

Room RoomOperator::roomOf(const std::string& path, const std::string& runs) {
  const RunFolderFiles folder(runs);
  const RunCatalogue   catalogue(&folder);
  return Room::of(RoomJSON::read(std::filesystem::path(path).filename().string(), textOf(path)), &catalogue);
}

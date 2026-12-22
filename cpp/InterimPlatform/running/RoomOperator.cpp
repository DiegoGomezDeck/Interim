#include "RoomOperator.hpp"

#include "OperatorScript.hpp"
#include "ProgressRoom.hpp"
#include "RoomJSON.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>


static const std::string USAGE         = "Usage: room-operator <restricted> <room.json> <script> [<snapshot>]\n";
static const size_t      FROM_SCRATCH  = 3;
static const size_t      FROM_SNAPSHOT = 4;

int RoomOperator::run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err) {
  if (arguments.size() != FROM_SCRATCH && arguments.size() != FROM_SNAPSHOT) {
    err << USAGE;
    return FAILURE;
  }
  try {
    const Room                          room = roomOf(arguments[1]);
    const OperatorScript                script(textOf(arguments[2]));
    const std::unique_ptr<HeadlessRoom> running = roomRunning(room, arguments, out);
    ProgressRoom                        progress(running.get(), script.cycles(), out);
    script.performOn(&progress);
    return SUCCESS;
  }
  catch (const std::exception& exception) {
    err << "room-operator: " << exception.what() << "\n";
    return FAILURE;
  }
}

std::unique_ptr<HeadlessRoom> RoomOperator::roomRunning(const Room& room, const std::vector<std::string>& arguments, std::ostream& out) {
  if (arguments.size() == FROM_SCRATCH) {
    return std::make_unique<HeadlessRoom>(room, arguments[0], out);
  }
  return std::make_unique<HeadlessRoom>(room, RoomSnapshot((std::filesystem::path(arguments[0]) / arguments[3]).string()), arguments[0], out);
}

std::string RoomOperator::textOf(const std::string& path) {
  std::ifstream file(path);
  if (!file) {
    throw std::runtime_error("cannot read " + path);
  }
  return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

Room RoomOperator::roomOf(const std::string& path) {
  return RoomJSON::read(std::filesystem::path(path).filename().string(), textOf(path));
}

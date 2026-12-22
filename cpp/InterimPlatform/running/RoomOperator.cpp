#include "RoomOperator.hpp"

#include "HeadlessRoom.hpp"
#include "OperatorScript.hpp"
#include "ProgressRoom.hpp"
#include "RoomJSON.hpp"

#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>


static const std::string USAGE     = "Usage: room-operator <restricted> <room.json> <script>\n";
static const size_t      ARGUMENTS = 3;

int RoomOperator::run(const std::vector<std::string>& arguments, std::ostream& out, std::ostream& err) {
  if (arguments.size() != ARGUMENTS) {
    err << USAGE;
    return FAILURE;
  }
  try {
    const Room           room = roomOf(arguments[1]);
    const OperatorScript script(textOf(arguments[2]));
    HeadlessRoom         running(room, arguments[0], out);
    ProgressRoom         progress(&running, script.cycles(), out);
    script.performOn(&progress);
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

Room RoomOperator::roomOf(const std::string& path) {
  return RoomJSON::read(std::filesystem::path(path).filename().string(), textOf(path));
}

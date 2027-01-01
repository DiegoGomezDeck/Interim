#include "RoomFile.hpp"

#include "RoomJSON.hpp"
#include "SetupJSON.hpp"

#include <stdexcept>


static const std::string UNNAMED   = "room.json";
static const std::string SEPARATOR = "/";

RoomFile::RoomFile(const std::string& demo, const std::string& json) :
  _demo(demo),
  _json(json)
{
}

RoomFile RoomFile::at(const std::string& path, const std::string& json) {
  const std::string folder = nameIn(folderOf(path));
  const std::string name   = nameIn(path);
  if (!isAName(name)) {
    return RoomFile(UNNAMED, json);
  }
  return RoomFile(isAName(folder) ? folder + SEPARATOR + name : name, json);
}

std::string RoomFile::folderOf(const std::string& path) {
  const size_t separator = path.rfind(SEPARATOR);
  return separator == std::string::npos ? "" : path.substr(0, separator);
}

std::string RoomFile::nameIn(const std::string& path) {
  const size_t separator = path.rfind(SEPARATOR);
  return separator == std::string::npos ? path : path.substr(separator + 1);
}

bool RoomFile::isAName(const std::string& part) {
  return !part.empty() && part != "." && part != "..";
}

const std::string& RoomFile::demo() const {
  return _demo;
}

const std::string& RoomFile::json() const {
  return _json;
}

bool RoomFile::isReadable() const {
  try {
    room();
    return true;
  }
  catch (const std::invalid_argument&) {
    return false;
  }
}

Room RoomFile::room() const {
  return RoomJSON::read(nameIn(_demo), _json);
}

RoomFile RoomFile::withSetup(const SetupValues& setup) const {
  return RoomFile(_demo, SetupJSON::putIn(_json, setup));
}

#include "RoomFile.hpp"

#include "RoomJSON.hpp"

#include <stdexcept>


static const std::string UNNAMED = "room.json";

RoomFile::RoomFile(const std::string& demo, const std::string& json) :
  _demo(demo),
  _json(json)
{
}

RoomFile RoomFile::at(const std::string& path, const std::string& json) {
  const std::filesystem::path file(path);
  const std::filesystem::path folder = file.parent_path().filename();
  const std::filesystem::path name   = file.filename();
  if (!isAName(name)) {
    return RoomFile(UNNAMED, json);
  }
  return RoomFile((isAName(folder) ? folder / name : name).generic_string(), json);
}

bool RoomFile::isAName(const std::filesystem::path& part) {
  return !part.empty() && part != "." && part != ".." && part != "/";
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
  catch (const std::invalid_argument& unreadable) {
    return false;
  }
}

Room RoomFile::room() const {
  return RoomJSON::read(std::filesystem::path(_demo).filename().string(), _json);
}

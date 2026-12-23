#include "RoomFile.hpp"

#include "RoomJSON.hpp"

#include <filesystem>
#include <stdexcept>


RoomFile::RoomFile(const std::string& demo, const std::string& json) :
  _demo(demo),
  _json(json)
{
}

RoomFile RoomFile::at(const std::string& path, const std::string& json) {
  const std::filesystem::path file(path);
  return RoomFile((file.parent_path().filename() / file.filename()).generic_string(), json);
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

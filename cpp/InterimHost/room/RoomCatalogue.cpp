#include "RoomCatalogue.hpp"

#include "RoomJSON.hpp"

#include <exception>


RoomCatalogue::RoomCatalogue(const RunFolder* folder, const RunCatalogue* runs) :
  _files(),
  _rooms(),
  _problems()
{
  try {
    addAll(folder, runs);
  }
  catch (const std::exception& unlisted) {
    _problems.push_back(unlisted.what());
  }
}

void RoomCatalogue::addAll(const RunFolder* folder, const RunCatalogue* runs) {
  for (const std::string& file : RunCatalogue::catalogueFiles(folder)) {
    add(folder, file, runs);
  }
}

void RoomCatalogue::add(const RunFolder* folder, const std::string& file, const RunCatalogue* runs) {
  try {
    _rooms.push_back(Room::of(RoomJSON::read(file, folder->text(file)), runs));
    _files.push_back(file);
  }
  catch (const std::exception& refused) {
    _problems.push_back(refused.what());
  }
}

int RoomCatalogue::size() const {
  return (int) _rooms.size();
}

const std::string& RoomCatalogue::file(int index) const {
  return _files.at((size_t) index);
}

const Room& RoomCatalogue::room(int index) const {
  return _rooms.at((size_t) index);
}

const std::vector<std::string>& RoomCatalogue::problems() const {
  return _problems;
}

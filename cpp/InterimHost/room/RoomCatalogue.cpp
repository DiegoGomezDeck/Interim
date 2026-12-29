#include "RoomCatalogue.hpp"

#include "RoomJSON.hpp"
#include "RunCatalogue.hpp"
#include "SharedConversions.hpp"

#include <exception>


RoomCatalogue::RoomCatalogue(const RunFolder* folder) :
  _files(),
  _rooms(),
  _problems()
{
  try {
    addAll(folder);
  }
  catch (const std::exception& unlisted) {
    _problems.push_back(unlisted.what());
  }
}

void RoomCatalogue::addAll(const RunFolder* folder) {
  for (const std::string& file : RunCatalogue::catalogueFiles(folder)) {
    add(folder, file);
  }
}

void RoomCatalogue::add(const RunFolder* folder, const std::string& file) {
  try {
    _rooms.push_back(RoomJSON::read(file, folder->text(file)));
    _files.push_back(file);
  }
  catch (const std::exception& refused) {
    _problems.push_back(refused.what());
  }
}

int RoomCatalogue::size() const {
  return SharedConversions::toInt(_rooms.size());
}

const std::string& RoomCatalogue::file(int index) const {
  return _files.at(SharedConversions::toIndex(index));
}

const Room& RoomCatalogue::room(int index) const {
  return _rooms.at(SharedConversions::toIndex(index));
}

const std::vector<std::string>& RoomCatalogue::problems() const {
  return _problems;
}

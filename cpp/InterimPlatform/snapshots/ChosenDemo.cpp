#include "ChosenDemo.hpp"


ChosenDemo::ChosenDemo(const RoomFile& file, const Room& room) :
  _file(file),
  _room(room)
{
}

ChosenDemo ChosenDemo::carriedBy(const RoomSnapshot& snapshot) {
  const RoomFile& file = snapshot.roomFile();
  return ChosenDemo(file, snapshot.roomOr(file.room()));
}

ChosenDemo ChosenDemo::openedWith(const RoomSnapshot& snapshot) const {
  return ChosenDemo(RoomFile(name(), snapshot.roomFileOr(_file).json()), snapshot.roomOr(_room).withEntry(_room.entry()));
}

const RoomFile& ChosenDemo::file() const {
  return _file;
}

const Room& ChosenDemo::room() const {
  return _room;
}

const std::string& ChosenDemo::name() const {
  return _file.demo();
}

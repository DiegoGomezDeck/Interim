#include "RoomMachine.hpp"


RoomMachine::RoomMachine(const std::string& label, const Run& run, bool onTheRoomCable) :
  _label(label),
  _run(run),
  _onTheRoomCable(onTheRoomCable)
{
}

const std::string& RoomMachine::label() const {
  return _label;
}

const Run& RoomMachine::run() const {
  return _run;
}

bool RoomMachine::isOnTheRoomCable() const {
  return _onTheRoomCable;
}

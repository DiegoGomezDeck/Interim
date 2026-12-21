#include "RoomMachine.hpp"


RoomMachine::RoomMachine(const std::string& label, const Run& run) :
  _label(label),
  _run(run)
{
}

const std::string& RoomMachine::label() const {
  return _label;
}

const Run& RoomMachine::run() const {
  return _run;
}

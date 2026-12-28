#include "TaskGroup.hpp"


std::string TaskGroup::of(Task task) {
  switch (task) {
    case Task::EMULATOR:
      return "emulator";
    case Task::KSEC:
    case Task::KWD:
    case Task::TRIDENT_OUTPUT:
    case Task::TRIDENT_INPUT:
      return "disk";
    case Task::ETHER:
      return "Ethernet";
    case Task::MRT:
      return "memory refresh";
    case Task::DWT:
    case Task::CURT:
    case Task::DHT:
    case Task::DVT:
      return "display";
    default:
      return "other";
  }
}

std::vector<std::string> TaskGroup::all() {
  return { of(Task::EMULATOR), of(Task::DWT), of(Task::MRT), of(Task::KWD), of(Task::ETHER), of(Task::PART) };
}

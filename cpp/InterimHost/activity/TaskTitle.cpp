#include "TaskTitle.hpp"

#include "cpu/MicrocodeNames.hpp"
#include "words/Octal.hpp"


bool TaskTitle::isNamed(Task task) {
  return MicrocodeNames::task(task) != "unused";
}

std::string TaskTitle::nameOf(Task task) {
  return isNamed(task) ? MicrocodeNames::task(task) : of(task);
}

std::string TaskTitle::of(Task task) {
  switch (task) {
    case Task::EMULATOR:
      return "emulator";
    case Task::ORBIT:
      return "Orbit";
    case Task::TRIDENT_OUTPUT:
      return "Trident output";
    case Task::KSEC:
      return "disk sector";
    case Task::ETHER:
      return "Ethernet";
    case Task::MRT:
      return "memory refresh";
    case Task::DWT:
      return "display word";
    case Task::CURT:
      return "cursor";
    case Task::DHT:
      return "display horizontal";
    case Task::DVT:
      return "display vertical";
    case Task::PART:
      return "parity";
    case Task::KWD:
      return "disk word";
    case Task::TRIDENT_INPUT:
      return "Trident input";
    default:
      return "task " + Octal::text((int) task);
  }
}

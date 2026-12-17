#include "MicrocodeNames.hpp"


std::string MicrocodeNames::task(Task task) {
  switch (task) {
    case Task::EMULATOR:
      return "emulator";
    case Task::KSEC:
      return "KSEC";
    case Task::ETHER:
      return "ETHER";
    case Task::MRT:
      return "MRT";
    case Task::DWT:
      return "DWT";
    case Task::CURT:
      return "CURT";
    case Task::DHT:
      return "DHT";
    case Task::DVT:
      return "DVT";
    case Task::PART:
      return "PART";
    case Task::KWD:
      return "KWD";
    default:
      return "unused";
  }
}

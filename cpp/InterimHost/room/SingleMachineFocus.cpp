#include "SingleMachineFocus.hpp"


SingleMachineFocus::SingleMachineFocus(FocusableMachine* machine, AudioSink* speaker) :
  RoomFocus(only(machine), speaker, machine)
{
}

std::vector<FocusableMachine*> SingleMachineFocus::only(FocusableMachine* machine) {
  std::vector<FocusableMachine*> machines;
  machines.push_back(machine);
  return machines;
}

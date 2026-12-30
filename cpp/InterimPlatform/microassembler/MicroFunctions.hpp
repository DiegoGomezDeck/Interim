#ifndef MicroFunctions_hpp
#define MicroFunctions_hpp

#include "microassembler/MicroInstructionDraft.hpp"
#include "microcode/Task.hpp"

#include <string>


class MicroFunctions {
public:
  static void perform(const std::string& name, Task task, MicroInstructionDraft* draft);

  static bool isBusDestination(const std::string& name, Task task);

  static void loadFromBus(const std::string& destination, Task task, MicroInstructionDraft* draft);

  static bool branches(const std::string& name);

};


#endif

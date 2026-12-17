#include "UnemulatedFunctionRefusal.hpp"

#include "cpu/MicrocodeNames.hpp"
#include "words/Octal.hpp"


UnemulatedFunctionRefusal::UnemulatedFunctionRefusal(const TaskSpecificFunctions* functions, Task task, int mpc) :
  _functions(functions),
  _task(task),
  _mpc(mpc)
{
}

std::string UnemulatedFunctionRefusal::message(const MicroInstruction& instruction) const {
  return "task " + Octal::text((int) _task) + " (" + MicrocodeNames::task(_task) + ") mpc " + Octal::text(_mpc) + ": " +
         refusedFields(instruction) + " not emulated yet";
}

std::string UnemulatedFunctionRefusal::refusedFields(const MicroInstruction& instruction) const {
  std::string fields = "";
  if (instruction.hasTaskSpecificBS() && refuses(instruction.bsAlone())) {
    fields = listed(fields, "BS " + MicrocodeNames::bs(_task, instruction.bs()));
  }
  if (refuses(instruction.f1Alone())) {
    fields = listed(fields, "F1 " + MicrocodeNames::f1(_task, instruction.f1()));
  }
  if (refuses(instruction.f2Alone())) {
    fields = listed(fields, "F2 " + MicrocodeNames::f2(_task, instruction.f2()));
  }
  return fields;
}

bool UnemulatedFunctionRefusal::refuses(const MicroInstruction& fieldAlone) const {
  return !_functions->isEmulated(fieldAlone);
}

std::string UnemulatedFunctionRefusal::listed(const std::string& fields, const std::string& field) const {
  if (fields.empty()) {
    return field;
  }
  return fields + ", " + field;
}

#ifndef UnemulatedFunctionRefusal_hpp
#define UnemulatedFunctionRefusal_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/TaskSpecificFunctions.hpp"
#include "microcode/Task.hpp"

#include <string>


class UnemulatedFunctionRefusal {
private:
  const TaskSpecificFunctions* const _functions;
  const Task                         _task;
  const int                          _mpc;

  std::string refusedFields(const MicroInstruction& instruction) const;

  bool refuses(const MicroInstruction& fieldAlone) const;

  std::string listed(const std::string& fields, const std::string& field) const;

public:
  UnemulatedFunctionRefusal(const TaskSpecificFunctions* functions, Task task, int mpc);

  std::string message(const MicroInstruction& instruction) const;

};


#endif

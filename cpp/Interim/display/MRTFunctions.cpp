#include "MRTFunctions.hpp"

#include "microcode/Task.hpp"


MRTFunctions::MRTFunctions(DisplayController* controller) :
  DisplayTaskFunctions(controller, Task::MRT)
{
}

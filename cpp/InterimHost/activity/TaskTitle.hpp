#ifndef TaskTitle_hpp
#define TaskTitle_hpp

#include "microcode/Task.hpp"

#include <string>


class TaskTitle {
public:
  static std::string of(Task task);

  static std::string nameOf(Task task);

  static bool isNamed(Task task);

};


#endif

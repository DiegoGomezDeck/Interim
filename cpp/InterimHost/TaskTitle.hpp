#ifndef TaskTitle_hpp
#define TaskTitle_hpp

#include "cpu/Task.hpp"

#include <string>


class TaskTitle {
public:
  static std::string of(Task task);

  static bool isNamed(Task task);

};


#endif

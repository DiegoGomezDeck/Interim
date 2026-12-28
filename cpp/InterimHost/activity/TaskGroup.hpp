#ifndef TaskGroup_hpp
#define TaskGroup_hpp

#include "microcode/Task.hpp"

#include <string>
#include <vector>


class TaskGroup {
public:
  static std::string of(Task task);

  static std::vector<std::string> all();

};


#endif

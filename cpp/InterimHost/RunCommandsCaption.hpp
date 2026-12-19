#ifndef RunCommandsCaption_hpp
#define RunCommandsCaption_hpp

#include "RunCommand.hpp"

#include <string>
#include <vector>


class RunCommandsCaption {
public:
  static std::string title();

  static std::string detail(const std::vector<RunCommand>& commands);

  static bool isMenu(const std::vector<RunCommand>& commands);

};


#endif
